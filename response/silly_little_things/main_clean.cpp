#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>//sockaddr_in, AF_INET, port/address structs
#include <arpa/inet.h>//inet_ntop, IP conversion
#include "Response.hpp"
#include <unistd.h>//close()
#include <poll.h>
#include <vector>
#include "Client.hpp"
#include <map>
#include "utility_functions.hpp"
#include <cstring>
#include <cerrno>
#include <fcntl.h>//fcntl

#define PORT 8080


int set_nonblocking(int fd)
{
	int flags = fcntl(fd, F_GETFL, 0);
	if(flags == -1)
	{
		std::cerr << "fcntl F_GETFL" << std::endl;
		return -1;
	}

	if(fcntl(fd, F_SETFL, flags | O_NONBLOCK) == -1)
	{
		std::cerr << "fcntl F_SETFL" << std::endl;
		return -1;
	}
	return 0;
}

int create_server_socket(int port)
{
	int server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (server_fd < 0)
	{
		std::cerr << "socket failed" << std::endl;
		return -1;
	}

	if (set_nonblocking(server_fd) == -1)
	{
		close(server_fd);
		return -1;
	}

	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(port);
	address.sin_addr.s_addr = INADDR_ANY;

	int opt = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt) < 0))
	{
		std::cerr << "setsockopt failed" << std::endl;
		close(server_fd);
		return -1;
	}

	if ( bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
	{
		std::cerr << "bind failed" << std::endl;
		close(server_fd);
		return -1;
	}

	if(listen(server_fd, 10) < 0)
	{
		std::cerr << "listen failed" << std::endl;
		close(server_fd);
		return -1;
	}




}