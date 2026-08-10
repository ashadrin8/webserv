#include "WebServer.hpp"
#include "Socket.hpp"
#include "ListeningSocket.hpp"
#include <stdexcept>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>

WebServer::WebServer(Config& config)
:_config(config)
{
}

addrinfo* WebServer::create_candidates(const std::string& host, int port)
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
		throw std::runtime_error("getaddrinfo failed could not resolve host '" + host + "': " + gai_strerror(status));
	}
	return results;
}

ListeningSocket* WebServer::find_listener(addrinfo* candidate)
{
	

	
	for (size_t i = 0; i < _listeners.size(); i++)
	{
		ListeningSocket* listener = _listeners[i];
		if (candidate->ai_addr == listener->getAddress())

	}	


}

void WebServer::init()
{
	for (size_t i = 0; i < _config.servers.size(); i++)
	{
		ServerConfig& curr_config = _config.servers[i];

		addrinfo* candidates = create_candidates(curr_config.host, curr_config.port);
		for (addrinfo* curr = candidates; curr != nullptr; curr = curr->ai_next)
		{
			if (isValidHost(curr))
			{

			}
			// check if exists already; lookup sockets for address:port, and family combo


		} 
		


	}
	checkout ServerConfigs
	getaddrinfo()
	loop over Candidates
		-create ListeningSockets();
		-add them to poll;




}




WebServer::~WebServer()
{
	for (size_t i = 0; i < _sockets.size(); i++)
		delete _sockets[i];
	_sockets.clear();
	_fds.clear();
}

//Register socket with the containers
void WebServer::add_socket(Socket* socket, short events)
{
	pollfd sock_poll;
	sock_poll.fd = socket->getFd();
	sock_poll.events = events;
	sock_poll.revents = 0;

	_sockets.push_back(socket);
	_fds.push_back(sock_poll);
}

void WebServer::remove_socket(size_t fds_index)
{
	delete _sockets[fds_index];

	_fds.erase(_fds.begin() + fds_index);
	_sockets.erase(_sockets.begin() + fds_index);
}

void WebServer::remove_socket_by_fd(int fd)
{
	for (size_t i = 0; i < _fds.size(); i++)
	{
		if (_fds[i].fd == fd)
		{
			remove_socket(i);
			return;
		}
	}
}

void WebServer::update_events(int fd, short events)
{
	for (auto it = _fds.begin(); it != _fds.end(); it++)
	{
		if (it->fd == fd)
		{
			it->events = events;
			return;
		}
	}
}

void WebServer::run()
{
	while (true)
	{
		int ready = poll(_fds.data(), _fds.size(), -1);
		if (ready < 0)
			throw std::runtime_error("poll failed");
		for (size_t i = 0; i < _fds.size();)
		{
			short revents = _fds[i].revents;

			if (revents & (POLLHUP | POLLERR | POLLNVAL))
			{
				remove_socket(i);
				continue;// skip i++, old index is now a new socket
			}
			_sockets[i]->handle_events(*this, revents);
			i++;
		}
	}
}


Config& WebServer::getConfig()
{
	return _config;
}
