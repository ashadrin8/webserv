#include "WebServer.hpp"
#include "Socket.hpp"
#include "ListeningSocket.hpp"
#include "ClientSocket.hpp"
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

	addrinfo* candidates = nullptr;

	const char* node;
	if (host.empty())
		node = nullptr;
	else
		node = host.c_str();
	
	std::string service = std::to_string(port);
	int status = getaddrinfo(node, service.c_str(), &hints, &candidates);
	if (status != 0)
	{
		throw std::runtime_error("getaddrinfo failed could not resolve host '" + host + "': " + gai_strerror(status));
	}
	return candidates;
}

// Finds a listening socket in _listeners vector by matching the candidates' Address, Port and Family
ListeningSocket* WebServer::find_listener(const addrinfo& candidate)
{
		
	int 		family = candidate.ai_family;
	std::string address;
	int			port;

	if (get_address_data(candidate, address, port) < 0)
		return nullptr;

	//find in _listeners
	for (size_t i = 0; i < _listeners.size(); i++)
	{
		ListeningSocket* listener = _listeners[i];
		if (listener->getAddress() == address &&
			listener->getPort() == port &&
			listener->getFamily() == family)
		{
			return listener;
		}
	}	

	//couldnt find it
	return nullptr;
}

void WebServer::init()
{
	for (size_t i = 0; i < _config.servers.size(); i++)
	{
		const ServerConfig& curr_config = _config.servers[i];

		addrinfo* candidates = create_candidates(curr_config.host, curr_config.port);
		for (addrinfo* curr = candidates; curr != nullptr; curr = curr->ai_next)
		{
			ListeningSocket* listener = find_listener(*curr);
			if (listener)
			{
				listener->add_serv_config(&curr_config);
			}
			else
			{
				listener = new ListeningSocket(*curr, curr_config);
				_listeners.push_back(listener);
				register_socket(listener, POLLIN);
			}
		} 
		freeaddrinfo(candidates);
	}
}

WebServer::~WebServer()
{
	for (size_t i = 0; i < _sockets.size(); i++)
		delete _sockets[i];
	_sockets.clear();
	_fds.clear();
}

//Register socket with the containers _sockets, _fds
void WebServer::register_socket(Socket* socket, short events)
{
	socket->setRegistrationId(_nextRegistrationId++);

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
		reap_children();
		int ready = poll(_fds.data(), _fds.size(), 1000);//wakes up 1x per second; -1 waits indefinitely
		if (ready < 0)
			throw std::runtime_error("poll failed");

		//snapshot
		std::vector<PollEvent> events;

		for (size_t i = 0; i < _fds.size(); ++i)
		{
			if (_fds[i].revents != 0)
				events.push_back({_fds[i].fd, _fds[i].revents, _sockets[i]->getRegistrationId()});
		}

		for (const auto& event : events)
		{			
			for (size_t i = 0; i < _fds.size(); ++i)
			{
				if(_fds[i].fd != event.fd)
					continue;

				if (_sockets[i]->getRegistrationId() != event.registrationId)
					continue;	

				_sockets[i]->handle_events(*this, event.revents);
				break;
			}
		}
		check_idle();
	}
}

void WebServer::check_idle()
{
	for (size_t i = 0; i < _sockets.size(); )
	{
		ClientSocket* client = dynamic_cast<ClientSocket*>(_sockets[i]);
		if (client && client->is_idle())
		{
			std::cout << "Closing idle client: " << client->getFd() << std::endl;
			remove_socket(i);
			continue;
		}
		if (client && client->state == WAITING_FOR_CGI && client->cgi_timed_out())
		{
			std::cout << "Closing idle client waiting for CGI: " << client->getFd() << std::endl;
			client->cleanup_cgi(*this, true);
			client->response.BadResponse(504);
			client->reading_done(*this);
			i = 0;
			continue;
		}
		++i;
	}
}

Config& WebServer::getConfig()
{
	return _config;
}


void WebServer::register_child(pid_t pid)
{
	if (pid > 0)
		_pending_children.push_back(pid);
}
void WebServer::reap_children()
{
	for (size_t i = 0; i < _pending_children.size();)
	{
		pid_t temp = _pending_children[i];
		int status = 0;
		pid_t result = waitpid(_pending_children[i], &status, WNOHANG);

		if (result > 0)
		{
			std::cout << "REAPED: " << temp << std::endl;
			_pending_children.erase(_pending_children.begin() + i);
		}
		else
			i++;
	}

}


void WebServer::printListeners() const
{
	std::cout << "---------- Open Listening Sockets:----------" << std::endl;
	for (size_t i = 0; i < _listeners.size(); i++)
	{
		std::cout << "---------- Listening Socket[" << i << "]----------" << std::endl;
		_listeners[i]->printSocket();
	}
	std::cout << "_listeners.size(): " << _listeners.size() << std::endl;

}
