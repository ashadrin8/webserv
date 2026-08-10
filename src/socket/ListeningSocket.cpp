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

ListeningSocket::ListeningSocket(addrinfo& candidate, ServerConfig& config)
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
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		closeFd();
		throw std::runtime_error("setsockopt");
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
	add_serv_config(config);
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
		throw std::runtime_error("accept failed");
	}
	ClientSocket* socket = new ClientSocket(client_fd, _configs);
	if (socket->setNonblocking() < 0)
	{
		delete socket;
		throw std::runtime_error("fcntl failed on client socket");
	}
	server.add_socket(socket, POLLIN);
}

void ListeningSocket::add_serv_config(ServerConfig& config)
{
	_configs.push_back(config);
}