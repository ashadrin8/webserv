#include "WebServer.hpp"
#include "Socket.hpp"
#include <stdexcept>

WebServer::WebServer(Config& config)
:_config(config)
{
}

void WebServer::init()
{
	// examine ServerConfigs
	// getaddrinfo()
	// loop Candidates
	//	-create ListeningSockets();
	// 	-add them to poll;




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
