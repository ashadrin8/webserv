#include "Socket.hpp"
#include "WebServer.hpp"
#include <poll.h>
#include "Response.hpp"
#include <cerrno>
#include <cstring>


Socket::Socket(int fd)
: _fd(fd)
{
}
Socket::~Socket()
{
	closeFd();
}
void Socket::closeFd()
{
	if (_fd >= 0)
	{
		close(_fd);
		_fd = -1;
	}
}

int Socket::getFd() const
{
	return _fd;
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

void Socket::throwSocketError(const std::string& function)
{
	int err = errno;

	closeFd();
	throw std::runtime_error(function + " failed: " + std::strerror(err));
}
