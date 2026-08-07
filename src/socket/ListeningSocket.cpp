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


ListeningSocket::ListeningSocket(ServerConfig& config)
: Socket(-1), _config(config)
{
	addrinfo* candidates = create_candidates(_config.host, _config.port);

	bool bound = false;

	for (addrinfo* curr = candidates; curr != nullptr; curr = curr->ai_next)
	{
		if (try_candidate(curr))
		{
			bound = true;
			break;
		}
	}
	freeaddrinfo(candidates);
	
	if(!bound)
		throw std::runtime_error("failed to bind to any candidates");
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



addrinfo* ListeningSocket::create_candidates(const std::string& host , int port)
{
	addrinfo hints{};
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	addrinfo* results = nullptr;

	const char* node;
	if (host.empty())
		node = nullptr;
	else
		node = host.c_str();

	std::string service = std::to_string(port);
	int status = getaddrinfo(node, service.c_str(), &hints, &results);
	if (status != 0)
	{
		std::string gai_strerror_msg = gai_strerror(status);
		throw std::runtime_error("getaddrinfo failed: " + gai_strerror_msg);
	}
	return (results);
}

bool ListeningSocket::try_candidate(addrinfo* candidate)
{
	_fd = socket(candidate->ai_family, candidate->ai_socktype, candidate->ai_protocol);
	
	if (_fd < 0)
		return false;

	int opt = 1;
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		closeFd();
		return false;
	}

	if (setNonblocking() < 0)
	{
		closeFd();
		return false;
	}
	if (bind(_fd, candidate->ai_addr, candidate->ai_addrlen) < 0)
	{
		closeFd();
		return false;
	}
	if (listen(_fd, SOMAXCONN) < 0)
	{
		closeFd();
		return false;
	}
	return true;
}