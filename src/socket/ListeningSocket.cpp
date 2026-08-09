#include <poll.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include "ListeningSocket.hpp"
#include "ClientSocket.hpp"
#include "WebServer.hpp"
// #include "ServerConfig.hpp"
///////////////////////////////////////////////////////////////////////////////
//SERVER SOCKET

ListeningSocket::ListeningSocket(addrinfo& candidate, ServerConfig& configs)
: Socket(-1), _family(candidate.ai_family), _address(configs.host), _port(configs.port)//call with host and port?
{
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
	add_serv_config(configs);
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



// addrinfo* ListeningSocket::create_candidates(const std::string& host , int port)
// {
// 	addrinfo hints{};
// 	hints.ai_family = AF_UNSPEC;
// 	hints.ai_socktype = SOCK_STREAM;
// 	hints.ai_protocol = IPPROTO_TCP;
// 	hints.ai_flags = AI_PASSIVE;

// 	addrinfo* results = nullptr;

// 	const char* node;
// 	if (host.empty())
// 		node = nullptr;
// 	else
// 		node = host.c_str();

// 	std::string service = std::to_string(port);
// 	int status = getaddrinfo(node, service.c_str(), &hints, &results);
// 	if (status != 0)
// 	{
// 		std::string gai_strerror_msg = gai_strerror(status);
// 		throw std::runtime_error("getaddrinfo failed: " + gai_strerror_msg);
// 	}
// 	return (results);
// }

void ListeningSocket::add_serv_config(ServerConfig& config)
{
	_configs.push_back(config);
}