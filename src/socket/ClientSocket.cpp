#include "ClientSocket.hpp"
#include <poll.h>
#include <WebServer.hpp>
#include <Response.hpp>
#include <cerrno>
#include <cstring>
#include <string>
#include <cctype> //for isxdigit()
#include "HttpException.hpp"
#include "RequestHandling.hpp"
#include "Cgi.hpp"
#include "CgiPipe.hpp"

ClientSocket::ClientSocket(int fd, std::vector<const ServerConfig *> configs)
	: Socket(fd), _configs(configs), state(READING_REQUEST), _bytesSent(0), _keepAlive(), _current_header_end(std::string::npos), _current_req_size(std::string::npos),
	_bytesRecv(0)
{
}
ClientSocket::~ClientSocket() = default; // definig it here, because the class has a unique_ptr member
// but doesn't know the size of what it points to in the header file. in the cpp file we already have
// all the dependencies to say destructor is default
	
bool ClientSocket::request_complete()
{
	if (_current_header_end == std::string::npos)
		return false;

	size_t body_start = _current_header_end; //\r\n\r\n
	size_t content_length = 0;
	// size_t max_size = 0;
	// if(route.location_config)
	// 	max_size = route.location_config->client_max_body_size;


	if (request.headers.find("content-length") != request.headers.end()) {
		content_length = std::stoul(request.headers["content-length"]);
		if (content_length > route.location_config->client_max_body_size)
		{
			response.BadResponse(413); // payload too large
			return true;
			// throw PayloadTooLarge(); // changed to throw because return let the rest of the response get overwritten in process_buffered_request
		}
	}
	if (request.chunked) {
		size_t final_chunk = _requestBuffer.find("0\r\n\r\n");
		if (final_chunk != std::string::npos) {
			_current_req_size = final_chunk + 5;
			return true;
		}
		else
			return false;
	}
	if (_requestBuffer.size() >= body_start + content_length) {
		_current_req_size = body_start + content_length;
		return true;
	}
	return false;
}



bool ClientSocket::headers_complete()
{
	_current_header_end = std::string::npos;
	_current_header_end = _requestBuffer.find("\r\n\r\n");
	if (_current_header_end == std::string::npos)
		return false;
	_current_header_end += 4;
	return true;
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

void ClientSocket::handle_write(WebServer& server)
{
	const char* data = _responseBuffer.c_str() + _bytesSent;
	size_t left = _responseBuffer.size() - _bytesSent;
	ssize_t sent = send(_fd, data, left, 0);

	if(sent > 0)//send success
	{
		_bytesSent += sent;

		if (_bytesSent >= _responseBuffer.size())
		{
			std::cout << "Sent " << _bytesSent << " bytes to fd: "<< _fd <<std::endl;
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
			{
				std::cout << "BUFFER WASNT EMPTY" << std::endl;
				process_buffered_request(server);
			}
			return;
		}
	}
	if (sent < 0)//send failed
	{
		// if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)//Ignore the blocking errors
		// 	return;
		server.remove_socket_by_fd(_fd);
		return;
	}

	if (sent == 0)
	{
		std::cout << "connection closed: " << _fd << std::endl;
		server.remove_socket_by_fd(_fd);
		return;
	}
}


// void ClientSocket::handle_write(WebServer &server)
// {
// 	// std::cout << "ClientSocket::handle_write()" << std::endl;
// 	// TODO: maybe support keeping the connection open?
// 	// response and request buuffer vectors?

// 	const char *data = _responseBuffer.c_str() + _bytesSent;
// 	size_t left = _responseBuffer.size() - _bytesSent;

// 	ssize_t sent = send(_fd, data, left, 0);

// 	if (sent > 0) // send success
// 	{
// 		_bytesSent += sent;

// 		if (_bytesSent >= _responseBuffer.size())
// 		{
// 			std::cerr << "RESPONSE COMPLETED fd=" << _fd
//           << " sent=" << _bytesSent
//           << " of=" << _responseBuffer.size() << std::endl;

// 			_responseBuffer.clear();
// 			_bytesSent = 0;
// 			server.remove_socket_by_fd(_fd);
// 		}
// 		return;
// 	}
// 	if (sent < 0) // send failed
// 	{
// 		if (errno == EAGAIN || errno == EWOULDBLOCK) // Ignore the blocking errors
// 			return;
// 		server.remove_socket_by_fd(_fd);
// 		return;
// 	}

// 	if (sent == 0)
// 	{
// 		server.remove_socket_by_fd(_fd);
// 		std::cout << "connection closed: " << _fd << std::endl;
// 		return;
// 	}
// }

void ClientSocket::handle_read(WebServer &server)
{
	// std::cout << "ClientSocket::handle_read()" << std::endl;

	if (state != READING_REQUEST)
		return;
	char buffer[100000];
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

size_t string_to_size_t_chunks(std::string& number_string) {
	if (number_string.empty())
		throw BadRequest();
	size_t length = number_string.size();
	if (length > 7)
		throw BadRequest();
	size_t value = 0;
	size_t result = 0;
	for (size_t i = 0; i < length; ++i) {
		if (!std::isxdigit(number_string[i])) // 0-9, a-f, A-F
			throw BadRequest();
		char c = number_string[i];
		if (c >= 'a')
			value = c - 'a' + 10;
		else if (c >= 'A')
			value = c - 'A' + 10;
		else
			value = c - '0';
		result = result * 16 + value;
	}
	return result;
}

void ClientSocket::decode_chunked()
{
	size_t headers_end = _current_header_end;
	std::string body = request.full_string.substr(headers_end);
	std::string new_body;
	size_t prev_sep = 0;
	size_t total_length = 0;
	while (1)
	{
		size_t sep = body.find("\r\n", prev_sep);
		if (sep == std::string::npos) {
			std::cerr << "Error: invalid chunked body - separator missing" << std::endl;
			response.BadResponse(400); //bad request. invalid body format
			return;
		}
		std::string number = body.substr(prev_sep, sep - prev_sep);
		size_t size = string_to_size_t_chunks(number);
		if (size == 0)
			break;
		total_length += size;

		if (route.location_config != nullptr) {
			if (total_length > route.location_config->client_max_body_size) {
				std::cerr << "Error: chunked body length exceeding the maximal body size" << std::endl;
				response.BadResponse(413); // payload too large
				return;
			}
		}
		else if (total_length > route.config->client_max_body_size) {
			std::cerr << "Error: chunked body length exceeding the maximal body size" << std::endl;
			response.BadResponse(413); // payload too large
			return;
		}

		if (sep + 2 + size + 2 > body.size()) {        // data or its closing CRLF is missing
			response.BadResponse(400);
			return;
		}
		if (body.compare(sep + 2 + size, 2, "\r\n") != 0) {
			std::cerr << "Error: chunk length doesn't match the declared size" << std::endl;
			response.BadResponse(400);
			return;
		}
		new_body.append(body, sep + 2, size);
		prev_sep = sep + 2 + size + 2;
	}
	request.full_string = request.full_string.substr(0, headers_end) + new_body;
}

void ClientSocket::handle_recv_success(const char *buffer, ssize_t bytes, WebServer &server)
{
	// this will create massive files, so uncommented :)
	// std::ofstream file("debug/client_" + std::to_string(_fd) + ".txt", std::ios::app | std::ios::binary);
	// file.write(buffer, bytes);
	// file.close();

	_requestBuffer.append(buffer, bytes);
	_bytesRecv += bytes;
	// std::cout << "client[" << _fd << "] recv: " << _bytesRecv / 1000 << " kB" << std::endl;
	// std::cout << "buffer after appended: " << _requestBuffer.size() << std::endl;
	process_buffered_request(server);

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

void ClientSocket::process_buffered_request(WebServer& server)
{
	try
	{
		// extract_headers() once;
		if(!headers_analyzed)
		{
			if (!headers_complete())
				return;
			std::string rawHeaders = _requestBuffer.substr(0, _current_header_end);
			std::cout << "RAW HEADERS: " << rawHeaders << std::endl;
			request.parse_head(rawHeaders);//analyses headers
			headers_analyzed = true;
			set_keepAlive(request);
		}
		
		if (!routing_done) {
			route = processRoute(_configs, request);
			routing_done = true;
		}

		// figure out lenght of the request() and set the _current_req_size
		if (!request_complete())
			return;
		if (response.error)
		{
			reading_done(server);
			_keepAlive = false;
			return;
		}
		std::cout << "client[" << _fd << "] recv: " << _bytesRecv / 1000 << " kB" << std::endl;// print final size
		//extract one request and remove it from the buffer
		request.full_string = _requestBuffer.substr(0, _current_req_size);
		_requestBuffer.erase(0, _current_req_size);
		// std::cout << "REQUEST: " <<  _requestBuffer.substr(0, 300) << std::endl;
		// if(_current_req_size > 1000)
		// 	std::cout << "REQUEST END: " <<  _requestBuffer.substr(_current_req_size - 300, _current_req_size) << std::endl;
		// else
		// 	std::cout << "REQUEST END: " <<  _requestBuffer.substr(0, _current_req_size) << std::endl;
		

		if (route.errorCode != 0)
		{
			std::cout << "route.type: TYPE:: " << route.type << std::endl;
			response.BadResponse(route.errorCode);
			reading_done(server);
			return;
		}

		if(request.chunked) {
			decode_chunked();
			if (response.error) {
				reading_done(server);
				return;
			}
		}
		
		request.parseBody();

		// determine set_keepAlive and route

		// validate body size
		if (route.config->client_max_body_size < request.body.size())
		{
			response.BadResponse(413); // payload too large
			reading_done(server);
			return
			// throw PayloadTooLarge(); // payload too large
		}

		// produce response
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
		_keepAlive = false;
		reading_done(server);
	}

}

void ClientSocket::handle_recv_error(WebServer &server)
{
	// if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR) // subject says we cant use errno for control flow :(((
	// 	return;
	std::cerr << "fd " << _fd << "'s recv failed: " << strerror(errno) << std::endl;
	server.remove_socket_by_fd(_fd);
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
	_responseBuffer = response.buildMeABuffer();

	std::cout << "RESPONSE STATUS: " << response.status << std::endl;
	std::cout << "RESPONSE HEADERS/BODY:\n"
			  << _responseBuffer.substr(0,300) << std::endl;

	_bytesSent = 0;
	state = WRITING_RESPONSE;
	server.update_events(_fd, POLLOUT);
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

void ClientSocket::clear_current_request()
{
	//TODO: clear CGI??

	request = Request();
	response = Response();
	route = Route();

	_current_header_end = std::string::npos;
	_current_req_size = std::string::npos;

	headers_analyzed = false;
	routing_done = false;

	_bytesRecv = 0;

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