#include "ClientSocket.hpp"
#include <poll.h>
#include <WebServer.hpp>
#include <Response.hpp>
#include <cerrno>
#include <cstring>
#include <string>
#include "HttpException.hpp"
#include "RequestHandling.hpp"
#include "Cgi.hpp"
#include "CgiPipe.hpp"


ClientSocket::ClientSocket(int fd, std::vector<const ServerConfig*> configs)
: Socket(fd), _configs(configs), state(READING_REQUEST), _bytesSent(0), _keepAlive(false)
{
}
ClientSocket::~ClientSocket() = default; // definig it here, because the class has a unique_ptr member
// but doesn't know the size of what it points to in the header file. in the cpp file we already have
// all the dependencies to say destructor is default

// parses request header for content-lenght, extracts the value and throws on duplicate entries
size_t get_content_length(const std::string &headers)
{
	size_t start = 0;
	size_t content_len = 0;
	bool found = false; // check for duplicates

	while (start < headers.size())
	{
		size_t end = headers.find("\r\n", start);
		if (end == std::string::npos)
			end = headers.size();

		std::string line = headers.substr(start, end - start);

		size_t colon = line.find(":");
		if (colon != std::string::npos)
		{
			std::string name = toLower(line.substr(0, colon));
			if (name == "content-length")
			{
				if (found)
					throw BadRequest();
				std::string value = trim_spaces(line.substr(colon + 1));
				try
				{
					content_len = strToSizeT(value);
				}
				catch (const std::exception &)
				{
					throw BadRequest();
				}
				found = true;
			}
		}

		if (end == headers.size())
			break;
		start = end + 2;
	}
	return content_len;
}

bool ClientSocket::request_complete(size_t& requestSize)
{
	// std::cout << "ClientSocket::request_complete()" << std::endl;
	std::string::size_type header_end = _requestBuffer.find("\r\n\r\n");
	if (header_end == std::string::npos)
		return false;

	size_t body_start = header_end + 4; //\r\n\r\n
	std::string headers = _requestBuffer.substr(0, header_end);

	size_t content_length = get_content_length(headers);
	if (content_length > CLIENT_MAX_BODY_SIZE)
	{
		response.BadResponse(413); // payload too large
		return true;
	}
	if (is_chunked())
		return (_requestBuffer.compare(_requestBuffer.size() - 5, 5, "0\r\n\r\n") == 0);	if (content_length > _requestBuffer.size() - body_start)
		return false;

	requestSize = body_start + content_length;
	return (true);
}

bool ClientSocket::headers_complete()
{
	std::string::size_type header_end = _requestBuffer.find("\r\n\r\n");
	if (header_end == std::string::npos)
		return false;
	return true;
}

bool ClientSocket::is_chunked()
{
	if (request.chunked)
		return true;
	size_t headers_end = _requestBuffer.find("\r\n\r\n");
	if (headers_end == std::string::npos)
		return false;
	size_t chunks = _requestBuffer.substr(0, headers_end).find("Transfer-Encoding: chunked");
	if (chunks != std::string::npos)
	{
		request.chunked = true;
		return true;
	}
	return false;
}

void ClientSocket::handle_events(WebServer &server, short revents)
{
	// std::cout << "ClientSocket::handle_events()" << std::endl;
	if (revents & (POLLERR | POLLHUP | POLLNVAL))
	{
		server.remove_socket_by_fd(_fd);
		return;
	}
	if (revents & POLLIN)
		handle_read(server);
	if (revents & POLLOUT)
		handle_write(server);
}

void ClientSocket::handle_write(WebServer &server)
{
	const char* data = _responseBuffer.c_str() + _bytesSent;
	size_t left = _responseBuffer.size() - _bytesSent;
	ssize_t sent = send(_fd, data, left, 0);

	if (sent > 0) // send success
	{
		_bytesSent += sent;

		if (_bytesSent >= _responseBuffer.size())
		{
			std::cerr << "RESPONSE COMPLETED fd=" << _fd
          << " sent=" << _bytesSent
          << " of=" << _responseBuffer.size() << std::endl;

			_responseBuffer.clear();
			_bytesSent = 0;

			//KEEP ALIVE
			if (!_keepAlive)
			{
				std::cout << "Closing non-persistent client FD: "
              	<< _fd << std::endl;
				server.remove_socket_by_fd(_fd);
				return;
			}
			clear_current_request();// clear request, route, response and CGI so
									// they can be reused for the new request in
									// the same socket connection
			
			state = READING_REQUEST;
			_idleSince = std::chrono::steady_clock::now();//time since last transmission in
			server.update_events(_fd, POLLIN);
			if (!_requestBuffer.empty())
				process_buffered_request(server);
			return;
		}
	}
	if (sent < 0) // send failed
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)//Ignore the blocking errors
			return;
		server.remove_socket_by_fd(_fd);
		return;
	}

	if (sent == 0)
	{
		server.remove_socket_by_fd(_fd);
		std::cout << "connection closed: " << _fd << std::endl;
		return;
	}
}

void ClientSocket::handle_read(WebServer &server)
{
	if (state != READING_REQUEST)
		return;
	char buffer[4200];
	ssize_t bytes_recv = recv(_fd, buffer, sizeof(buffer), 0);

	// RECV 0 - TRANSMISSION CLOSED
	if (bytes_recv == 0)
	{
		// close socket and return
		std::cout << "Connection with fd: " << _fd << " succesfully closed" << std::endl;
		server.remove_socket_by_fd(_fd);
		return;
	}

	// RECV SUCCESS
	if (bytes_recv > 0) // Recieved something
		handle_recv_success(buffer, bytes_recv, server);

	// RECV FAILED
	if (bytes_recv < 0)
		handle_recv_error(server);
}

void ClientSocket::decode_chunked()
{
	size_t headers_end = _requestBuffer.find("\r\n\r\n") + 4;
	std::string body = _requestBuffer.substr(headers_end);
	std::string new_body;
	size_t prev_sep = 0;
	int total_length = 0;
	while (1)
	{
		size_t sep = body.find("\r\n", prev_sep);
		if (sep == std::string::npos)
			break;
		std::string number = body.substr(prev_sep, sep - prev_sep);
		int size = std::stoi(number.c_str(), NULL, 16);
		if (size == 0)
			break;
		total_length += size;
		if (total_length > CLIENT_MAX_BODY_SIZE)
		{
			response.BadResponse(413); // payload too large
			return;
		}
		// std::string body_part = body.substr(prev_sep + sep + 2, size);
		new_body.append(body, sep + 2, size);
		prev_sep = sep + 2 + size + 2;
	}
	_requestBuffer = _requestBuffer.substr(0, headers_end) + new_body;
	std::cerr << "DECODED body bytes: " << new_body.size() << std::endl;
}

void ClientSocket::handle_recv_success(const char *buffer, ssize_t bytes, WebServer &server)
{
	_requestBuffer.append(buffer, bytes);
	std::cout << "Recieved " << bytes << " bytes from fd: " << _fd << std::endl;
	std::cout << "Current Requestsize: " << _requestBuffer.size() << std::endl;

	try
	{
		if (!headers_complete())
			return;
		if (!headers_analyzed)
		{
			std::cerr << "TEST REQUEST PATH=" << request.path
          << " body=" << request.body.size() << std::endl;
			request.parse_head(_requestBuffer);
			// request.print();

			route = processRoute(_configs, request);
			if (route.errorCode != 0)
			{
				response.BadResponse(route.errorCode);
				reading_done(server);
				return;
			}
			print_route(route);

			size_t content_length = std::strtoul(request.headers["content-length"].c_str(), NULL, 10);
			if (route.config->client_max_body_size < content_length)
			{
				response.BadResponse(413); // payload too large
				reading_done(server);
				return;
			}
			headers_analyzed = true;
		}
		if (!request_complete())
			return;
		if (request.chunked)
			decode_chunked();
		if (response.error)
		{
			reading_done(server);
			return;
		}

		request.full_string = _requestBuffer;
		request.parseBody();
		response = handleRequest(request, response, route);
		if (route.type == CGI)
		{
			reading_cgi(server);
			return;
		}
		reading_done(server);
	}
	catch (const HttpException &e)
	{
		std::cout << e.what() << std::endl;
		response.BadResponse(e.getErrCode());
		reading_done(server);
	}
}


void ClientSocket::set_keepAlive(const Request& request)
{
	_keepAlive = (request.version == "HTTP/1.1"); //Set to true for 1.1;

	auto header = request.headers.find("connection");
	if (header == request.headers.end())// Not found
		return;

	std::string value = toLower(header->second);

	if (value == "keep-alive")
		_keepAlive = true;
	else if (value == "close")
		_keepAlive = false;
}

void ClientSocket::handle_recv_success(const char* buffer, ssize_t bytes, WebServer& server)
{
	_requestBuffer.append(buffer, bytes);
	std::cout << "Recieved " << bytes << " bytes from fd: " << _fd << std::endl;
	std::cout << "Current Requestsize: " << _requestBuffer.size() << std::endl;
	process_buffered_request(server);
	// MOVED TO process_buffered_request()
	// try
	// {
	// 	if (!request_complete(requestSize))
	// 		return;
	// 	std::string rawRequest = _requestBuffer.substr(0, requestSize); //isolate first request
	// 	_requestBuffer.erase(0, requestSize);//remove the first request from the buffer
		
	// 	request.parse(rawRequest);
	// 	request.print();
	// 	set_keepAlive(request);
	// 	std::cout << "\n\nKEEP-ALIVE: " << _keepAlive << std::endl;
	// 	route = processRoute(_configs, request);
	// 	response = handleRequest(request, response, route, _configs);
	// 	response.print();
	// 	if (route.type == CGI) {
	// 		reading_cgi(server);
	// 		return;
	// 	}
	// 	reading_done(server);
	// }
	// catch (const HttpException& e)
	// {
	// 	std::cout << e.what() << std::endl;
	// 	response.BadResponse(e.getErrCode());
	// 	reading_done(server);
	// }
}

void ClientSocket::process_buffered_request(WebServer& server)
{
	size_t requestSize = 0;
	
	try
	{
		if (!request_complete(requestSize))
			return;
		std::string rawRequest = _requestBuffer.substr(0, requestSize); //isolate first request
		_requestBuffer.erase(0, requestSize);//remove the first request from the buffer
		
		request.parse(rawRequest);
		set_keepAlive(request);
		route = processRoute(_configs, request);
		response = handleRequest(request, response, route, _configs);
		if (route.type == CGI) {
			reading_cgi(server);
			return;
		}
		reading_done(server);
	}
	catch (const HttpException& e)
	{
		std::cout << e.what() << std::endl;
		response.BadResponse(e.getErrCode());
		reading_done(server);
	}
}

/////////////////////////////////////////////////TO HERE



















void ClientSocket::handle_recv_error(WebServer &server)
{
	if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
		return;
		return;
	std::cerr << "fd " << _fd << "'s recv failed: " << strerror(errno) << std::endl;
	server.remove_socket_by_fd(_fd);
	return;
	return;
}

void ClientSocket::reading_cgi(WebServer &server)
{
	state = WAITING_FOR_CGI;
	cgi = std::make_unique<CgiProcessor>(route, request, response);
	std::cerr << "REQUEST body bytes: " << request.body.size() << std::endl;
	cgi->process_cgi();
	if (response.error == true)
		response.BadResponse(response.status);
	server.update_events(_fd, 0); // waiting

	CgiPipe *pipe_to_cgi = new CgiPipe(cgi->pipe_to_cgi[1],
									   TO_CGI, cgi.get(), this);
	server.register_socket(pipe_to_cgi, POLLOUT);

	CgiPipe *pipe_from_cgi = new CgiPipe(cgi->pipe_from_cgi[0],
										 FROM_CGI, cgi.get(), this);
	server.register_socket(pipe_from_cgi, POLLIN);
}

void ClientSocket::reading_done(WebServer &server)
{
	if (_keepAlive)
		response.headers["connection"] = "keep-alive";
	else
		response.headers["connection"] = "close";
	_responseBuffer = response.buildMeABuffer();

	std::cout << "RESPONSE STATUS: " << response.status << std::endl;
	std::cout << "RESPONSE HEADERS/BODY:\n"
			  << _responseBuffer.substr(0,300) << std::endl;

	_bytesSent = 0;
	state = WRITING_RESPONSE;
	server.update_events(_fd, POLLOUT);
}

//resets current request structures in the ClientSocket (CGI, request, response, route) so they can be reused
void ClientSocket::clear_current_request()
{
	//TODO: clear CGI??

	request = Request();
	response = Response();
	route = Route();
}
//checks if a keep-alive socket that is in reading mode and not empty is idle for more than X seconds
bool ClientSocket::is_idle() const
{
	if (!_keepAlive)
		return false;

	if (state != READING_REQUEST)
		return false;

	//if not empty - part of the next request still not processed
	if (!_requestBuffer.empty())
		return false;	

	return (std::chrono::steady_clock::now() - _idleSince >= std::chrono::seconds(10));
}






//
// DEBUGGERY
//

void ClientSocket::print_client_socket_config()
{
	std::cout << "----- Client Socket -----" << std::endl;
	std::cout << "fd:			" << _fd << std::endl;
	std::cout << "Host:Port:		" << _configs[0]->host << ":" << _configs[0]->port << std::endl;
	std::cout << "-------------------------" << std::endl;
	std::cout << "Client Socket's servers:" << std::endl;
	for (size_t i = 0; i < _configs.size(); i++)
	{
		std::cout << "--- " << "Server #" << i << std::endl;
		print_server_names(_configs[i]->server_names);
		std::cout << "--- Root:		" << _configs[i]->root << std::endl;
		std::cout << "--- Index:		" << _configs[i]->index << std::endl;
		std::cout << "--- Autoindex:		" << _configs[i]->autoindex << std::endl;
		std::cout << "--- Max_body_size:	" << _configs[i]->client_max_body_size << std::endl;
		std::cout << std::endl;
	}
}

void ClientSocket::print_server_names(const std::vector<std::string> &server_names)
{
	std::cout << "--- Server_names:	";
	for (size_t i = 0; i < server_names.size(); i++)
	{
		std::cout << server_names[i] << " ";
	}
	std::cout << std::endl;
}