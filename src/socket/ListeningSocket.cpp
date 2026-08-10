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

	if (store_address_data(candidate) < 0)
		throw std::runtime_error("store_address_data");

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

int ListeningSocket::store_address_data(addrinfo& candidate)
{
	_family = candidate.ai_family;

	char host[NI_MAXHOST];
	char service[NI_MAXSERV];
	
	int status = getnameinfo(candidate.ai_addr, candidate.ai_addrlen,
		host, sizeof(host),
		service, sizeof(service),
		NI_NUMERICHOST | NI_NUMERICSERV);

	if (status != 0)
		return -1;

	_address = host;
	_port = std::atoi(service);

	return 0;
}

// int ListeningSocket::store_address_data (addrinfo& candidate)
// {
// 	_family = candidate.ai_family;
// 	char buffer[INET6_ADDRSTRLEN];//fits both v4 and v6
// 	if(_family == AF_INET)
// 	{
// 		const sockaddr_in* addr = reinterpret_cast<const sockaddr_in*>(candidate.ai_addr);

// 		//store port
// 		_port = ntohs(addr->sin_port);

// 		//store IP as string
// 		if (inet_ntop(AF_INET, &addr->sin_addr, buffer, sizeof(buffer)) == NULL)
// 			return -1;

// 	}
// 	else if(_family == AF_INET6)
// 	{
// 		const sockaddr_in6* addr = reinterpret_cast<const sockaddr_in6*>(candidate.ai_addr);
		
// 		//store port
// 		_port = ntohs(addr->sin6_port);
		
// 		//store IPv6
// 		if (inet_ntop(AF_INET6, &addr->sin6_addr, buffer, sizeof(buffer)) == NULL)
// 			return -1;
// 	}
// 	else
// 		return -1;

// 	_address = buffer;
// 	return 0;
// }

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