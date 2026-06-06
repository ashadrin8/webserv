#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <iostream>

class Client
{
	public:
		int fd;
		std::string requestBuffer;
		std::string responseBuffer;
		size_t bytesSent;

	Client()
	: fd(-1), bytesSent(0){};

	Client(int client_fd)
	: fd(client_fd), bytesSent(0){};
};


#endif