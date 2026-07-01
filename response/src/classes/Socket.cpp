#include "Socket.hpp"
#include "Poll_loop.hpp"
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

// ClientSocket::ClientSocket(int fd)
// : Socket(fd), bytesSent(0)
// {
// }

bool ClientSocket::request_complete()
{
	std::string::size_type 	
}

void ClientSocket::handle_events(PollLoop& loop, short revents)
{
	if (revents & POLLIN)
		handle_read(loop);
	else
		handle_write(loop);
}

void ClientSocket::handle_write(PollLoop& loop)
{
	(void)loop;
	std::cout << "TODO: ClientSocket::handle_write()" << std::endl;
	std::cout << _fd << std::endl;

}

void ClientSocket::handle_read(PollLoop& loop)
{
	std::cout << "TODO: ClientSocket::handle_read()" << std::endl;
	std::cout << _fd << std::endl;

	char buffer[4200];
	ssize_t bytes_recv = recv(_fd, buffer, sizeof(buffer), 0);

	if (bytes_recv = 0) //transmission successfuly closed
	{
		
	}
	if (bytes_recv > 0) //
	{
		_requestBuffer.append(buffer, bytes_recv);

		if(request_complete())
		{
			Response response;
			response.version = "HTTP/1.1";
			response.status = 200;
			response.reason = "OK";
			response.headers["Content-Type"] = "text/plain";
			response.headers["Connection"] = "close";
			response.body = "hi babes!\n";
			response.headers["Content-Length"] = std::to_string(response.body.size());

			_responseBuffer = response.buildMeABuffer();
			_bytesSent = 0;
			
			// handle_request()?
		}
	}

}

///////////////////////////////////////////////////////////////////////////////
//SERVER SOCKET

ListeningSocket::ListeningSocket(ServerConfig* config)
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
	address.sin_port = htons(_config->listen);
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

void ListeningSocket::handle_events(PollLoop& loop, short revents)
{
	if (revents & POLLIN)
		accept_client(loop);
}

void ListeningSocket::accept_client(PollLoop& poll_loop)
{

	std::cout << "ListeningSocket::accept_client()" << std::endl;
	int client_fd = accept(_fd, NULL, NULL);
	if (client_fd < 0)
	{
		throw std::runtime_error("accept failed");
	}
	ClientSocket* socket = new ClientSocket(client_fd);
	if (socket->setNonblocking() < 0)
	{
		delete socket;
		throw std::runtime_error("fcntl failed on client socket");
	}
	poll_loop.add_socket(socket, POLLIN);
}

// void ListeningSocket::handle_write(Poll_loop& loop)
// {
// 	std::cout << "TODO: ListeningSocket::handle_write()";
// 	(void)loop;
// }



