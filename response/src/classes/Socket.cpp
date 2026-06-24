#include "Socket.hpp"

Socket::Socket(int fd)
: _fd(fd)
{
}
void Socket::closeFd()
{
	if (_fd >= 0)
	{
		close(_fd);
		_fd = -1;
	}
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


ServerSocket::ServerSocket(Server_config* config)
: Socket(-1)
{
	_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (_fd < 0)
		throw::std::runtime_error("socket failed");

	// take care of the address in use situation
	int opt = 1;
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		closeFd();
		throw::std::runtime_error("setsockopt failed");
	}

	if (setNonblocking() < 0)
	{
		closeFd();
		throw::std::runtime_error("fcntl failed");
	}

	// TODO: make it IPv6 and 4 flexible - look into hints thing again
	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(config->listen);
	address.sin_addr.s_addr = INADDR_ANY;//TODO 

	if (bind(_fd, reinterpret_cast<sockaddr*>(&address)))
	if (listen())

	



}









