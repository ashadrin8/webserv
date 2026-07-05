#include "Socket.hpp"
#include "EventLoop.hpp"
#include <poll.h>
#include "Response.hpp"

Socket::Socket(int fd)
: _fd(fd)
{
}
Socket::~Socket()
{
	closeFd();
}
void Socket::closeFd()
{
	if (_fd >= 0)
	{
		close(_fd);
		_fd = -1;
	}
}

int Socket::getFd() const
{
	return _fd;
}

int Socket::setNonblocking()
{
	int flags = fcntl(_fd, F_GETFL, 0);
	if (flags == -1)
		return -1;
	flags |= O_NONBLOCK;
	if (fcntl(_fd, F_SETFL, flags) == -1)
		return -1;
	return 0;
}

///////////////////////////////////////////////////////////////////////////////
//CLIENT SOCKET

// ClientSocket::ClientSocket()
// : Socket(-1)
// {
// }

ClientSocket::ClientSocket(int fd, ServerConfig& config)
: Socket(fd), _config(config), _bytesSent(0)
{
}

//Extract the "Content-Length value from the request headers and return an unsigned long"
size_t get_content_length(std::string& headers)
{
	std::string key = "Content-Length";

	std::string::size_type position = headers.find(key);//TODO: should parse case insensitive

	if (position == std::string::npos)
		return 0;
	
	position += key.length();
	size_t header_len = headers.size();

	while (position < header_len && (headers[position] == ' ' || headers[position] == '\t' || headers[position] == ':'))
		position++;

	size_t line_end = headers.find("\r\n", position);
	if (line_end == std::string::npos)
		line_end = header_len;

	std::string value = headers.substr(position, line_end - position);
	return strtoul(value.c_str(), NULL, 10);
}

bool ClientSocket::request_complete()
{
	std::string::size_type header_end = _requestBuffer.find("\r\n\r\n");
	if (header_end == std::string::npos)
		return false;
	
		size_t body_start = header_end + 4;
		std::string headers = _requestBuffer.substr(0, header_end);
		size_t content_length = get_content_length(headers);

	return (_requestBuffer.size() >= body_start + content_length);
}

void ClientSocket::handle_events(EventLoop& loop, short revents)
{
	if (revents & (POLLERR | POLLHUP | POLLNVAL))
	{
		loop.remove_socket_by_fd(_fd);
		return;
	}
	if (revents & POLLIN)
		handle_read(loop);
	if (revents & POLLOUT)
		handle_write(loop);
}

void ClientSocket::handle_write(EventLoop& loop)
{
	// (void)loop;
	// std::cout << "TODO: ClientSocket::handle_write()" << std::endl;
	// std::cout << _fd << std::endl;
	// TODO: maybe support keeping the connection open?
	// response and request buuffer vectors?

	const char* data = _responseBuffer.c_str() + _bytesSent;
	size_t left = _responseBuffer.size() - _bytesSent;

	ssize_t sent = send(_fd, data, left, 0);

	if(sent > 0)//send success
	{
		_bytesSent += sent;

		if (_bytesSent >= _responseBuffer.size())
		{
			std::cout << "Sent " << _bytesSent << " bytes to "<< _fd <<std::endl;
			_responseBuffer.clear();
			_bytesSent = 0;
			loop.remove_socket_by_fd(_fd);
		}
		return;
	}
	if (sent < 0)//send failed
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)//Ignore the blocking errors
			return;
		loop.remove_socket_by_fd(_fd);
		return;
	}

	if (sent == 0)
	{
		loop.remove_socket_by_fd(_fd);
		return;
	}
}

void ClientSocket::handle_read(EventLoop& loop)
{
	// std::cout << "TODO: ClientSocket::handle_read()" << std::endl;
	// std::cout << _fd << std::endl;

	char buffer[4200];
	ssize_t bytes_recv = recv(_fd, buffer, sizeof(buffer), 0);

	if (bytes_recv == 0) //transmission successfuly closed
	{
		// close socket and return
		std::cout << "Connection with fd: " << _fd << " succesfully closed" << std::endl;
		loop.remove_socket_by_fd(_fd);
		return ;
	}
	if (bytes_recv > 0) // Recieved something
	{
		_requestBuffer.append(buffer, bytes_recv);
		std::cout << "Recieved " << bytes_recv << " bytes from " << _fd << std::endl;
		std::cout << "Current Requestsize: " << _requestBuffer.size() << std::endl; 
		if(request_complete())
		{
			// TODO: RESPONSE HANDLER?
			// Parse request and build a response?
			Response response;
			response.version = "HTTP/1.1";
			response.status = 200;
			response.reason = "OK";
			response.headers["Content-Type"] = "text/plain";
			response.headers["Connection"] = "close";
			response.body.assign(50 * 1024 * 1024, 'A');
			// response.body = "hi babes!\n";
			response.headers["Content-Length"] = std::to_string(response.body.size());

			_responseBuffer = response.buildMeABuffer();
			_bytesSent = 0;
			loop.update_events(_fd, POLLOUT);
		}
	}
	if(bytes_recv < 0)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
			return;
		std::cerr << "fd " << _fd << "'s recv failed: " << strerror(errno) << std::endl;
		loop.remove_socket_by_fd(_fd);
		return;
	}
}

///////////////////////////////////////////////////////////////////////////////
//SERVER SOCKET

ListeningSocket::ListeningSocket(ServerConfig& config)
: Socket(-1), _config(config)
{
	_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (_fd < 0)
		throw std::runtime_error("socket failed");

	// take care of the address in use situation
	int opt = 1;
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		closeFd();
		throw std::runtime_error("setsockopt failed");
	}

	if (setNonblocking() < 0)
	{
		closeFd();
		throw std::runtime_error("fcntl failed");
	}

	// TODO: make it IPv6 and 4 flexible - look into hints thing again
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(_config.listen);
	address.sin_addr.s_addr = INADDR_ANY;//TODO

	if (bind(_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
	{
		closeFd();
		throw std::runtime_error("bind failed");
	}

	if (listen(_fd, SOMAXCONN) < 0)
	{
		closeFd();
		throw std::runtime_error("listen failed");
	}
	std::cout << "ListeningSocket fd: " << _fd << std::endl;
}

void ListeningSocket::handle_events(EventLoop& loop, short revents)
{
	if (revents & POLLIN)
		accept_client(loop);
}

void ListeningSocket::accept_client(EventLoop& poll_loop)
{

	std::cout << "ListeningSocket::accept_client()" << std::endl;
	int client_fd = accept(_fd, NULL, NULL);
	if (client_fd < 0)
	{
		throw std::runtime_error("accept failed");
	}
	ClientSocket* socket = new ClientSocket(client_fd, _config);
	if (socket->setNonblocking() < 0)
	{
		delete socket;
		throw std::runtime_error("fcntl failed on client socket");
	}
	poll_loop.add_socket(socket, POLLIN);
}



