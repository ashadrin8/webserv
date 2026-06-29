#include "Poll_loop.hpp"
#include "Socket.hpp"
#include <stdexcept>

PollLoop::PollLoop(Config& config)
:_config(config)
{

}

//Register socket with the containers
void PollLoop::add_socket(Socket* socket, short events)
{
	pollfd sock_poll;
	sock_poll.fd = socket->getFd();
	sock_poll.events = events;
	sock_poll.revents = 0;

	_sockets.push_back(socket);
	_fds.push_back(sock_poll);
}

void PollLoop::remove_socket(size_t fds_index)
{
	_fds.erase(_fds.begin()  + fds_index);
	_sockets.erase(_sockets.begin() + fds_index);
}

void PollLoop::run()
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
