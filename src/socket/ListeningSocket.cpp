#include <poll.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include "ListeningSocket.hpp"
#include "ClientSocket.hpp"
#include "WebServer.hpp"
#include <arpa/inet.h>
// #include "ServerConfig.hpp"
///////////////////////////////////////////////////////////////////////////////
//SERVER SOCKET

ListeningSocket::ListeningSocket(const addrinfo& candidate, const ServerConfig& config)
: Socket(-1)//call with host and port?
{

	// if (store_address_data(candidate) < 0)
	// 	throw std::runtime_error("store_address_data");
	_family = candidate.ai_family;
	if (get_address_data(candidate, _address, _port) < 0)
		throw std::runtime_error("get_address_data");

	_fd = socket(candidate.ai_family, candidate.ai_socktype, candidate.ai_protocol);
	if (_fd < 0)
	{
		throw std::runtime_error("socket");
	}
	
	int opt = 1;
	// set socket address to be reusable
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		closeFd();
		throw std::runtime_error("setsockopt: reuse addr");
	}

	// set the socket to only handle IPv6 and not sometimes IPv4 as well - IPv4 gets its own listening socket
	if(_family == AF_INET6)
	{
		if(setsockopt(_fd, IPPROTO_IPV6, IPV6_V6ONLY, &opt, sizeof(opt)) < 0)
		{
			closeFd();
			throw std::runtime_error("setsockopt: v6 only");
		}
	}

	if (setNonblocking() < 0)
	{
		closeFd();
		throw std::runtime_error("setNonblocking()");
	}
	if (bind(_fd, candidate.ai_addr, candidate.ai_addrlen) < 0)
	{
		closeFd();
		throw std::runtime_error("bind failed");
	}
	if (listen(_fd, SOMAXCONN) < 0)
	{
		closeFd();
		throw std::runtime_error("listen");
	}
	add_serv_config(&config);
	printSocket();
}

void ListeningSocket::handle_events(WebServer& server , short revents)
{
	if (revents & POLLIN)
		accept_client(server);
}

void ListeningSocket::accept_client(WebServer& server)
{

	std::cout << "ListeningSocket::accept_client()" << std::endl;
	int client_fd = accept(_fd, NULL, NULL);
	if (client_fd < 0)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return;
		throw std::runtime_error("accept failed");
	}
	ClientSocket* socket = new ClientSocket(client_fd, _configs);
	if (socket->setNonblocking() < 0)
	{
		delete socket;
		throw std::runtime_error("fcntl failed on client socket");
	}
	server.register_socket(socket, POLLIN);
}

void ListeningSocket::add_serv_config(const ServerConfig* config)
{
	_configs.push_back(config);
}

void ListeningSocket::printSocket() const
{
	std::cout << "---------------- ListeningSocket -----------------" << std::endl;
	std::cout << "_fd:		" << _fd << std::endl;
	if(_family == AF_INET6)
	{
		std::cout << "IP:PORT:	["<< _address << "]:" << _port << std::endl;
		std::cout << "family		" << "IPv6" << std::endl;
	}
	else
	{
		std::cout << "IP:PORT:	" << _address << ":" << _port << std::endl;
		std::cout << "family:		"<< "IPv4" << std::endl;
	}
}