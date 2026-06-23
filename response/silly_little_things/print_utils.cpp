// #include "utility_functions.hpp"
#include <poll.h>//pollfd
#include <arpa/inet.h>//inet_ntop, IP conversion
#include <netinet/in.h>//sockaddr_in, AF_INET, port/address structs
#include <iostream>
#include <vector>
#include "Client.hpp"

// Print socket IP:port with just its fd
void print_socket(int sfd)
{
	sockaddr_in actual_address{};
	socklen_t len = sizeof(actual_address);
	if (getsockname(sfd, reinterpret_cast<sockaddr*>(&actual_address), &len) != 0)
		// perror("print: no socket?");
		std::cerr << "print_socket(): no socket" << std::endl;

	char ip[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &actual_address.sin_addr, ip, sizeof(ip));

	std::cout << "sfd:		" << sfd << std::endl;
	std::cout << "IP:		" << ip << ":" << ntohs(actual_address.sin_port) << std::endl;
	// std::cout << "sin_family:	" << actual_address.sin_family << std::endl;
}

void poll_revent(short revents)
{
	if (revents == 0)
	{
		std::cout << "none";
		return;
	}

	bool first = true;

	if(revents & POLLIN)
	{
		if(!first)
			std::cout << "|";
		std::cout << "POLLIN";
		first = false;
	}
	if(revents & POLLOUT)
	{
		if(!first)
			std::cout << "|";
		std::cout << "POLLOUT";
		first = false;
	}
	if(revents & POLLERR)
	{
		if(!first)
			std::cout << "|";
		std::cout << "POLLERR";
		first = false;
	}
	if(revents & POLLHUP)
	{
		if(!first)
			std::cout << "|";
		std::cout << "POLLHUP";
		first = false;
	}
	if(revents & POLLNVAL)
	{
		if(!first)
			std::cout << "|";
		std::cout << "POLLNVAL";
		first = false;
	}
}

void print_poll_revents(std::vector<pollfd>& fds)
{

	std::cout << "poll fds:" << std::endl;

	for (auto it = fds.begin(); it != fds.end(); ++it)
	{
		std::cout << "fd " << it->fd << " revents:[";
		poll_revent(it->revents);
		std::cout << "]" << std::endl;
	}
}

void print_client(Client& c)
{
	std::cout << "(fd: " << c.fd << "," << std::endl;
	std::cout << "	requestBuffer:	" << "\"" << c.requestBuffer <<"\","<< std::endl;
	std::cout << "	responseBuffer:	" << "\"" << c.responseBuffer <<"\""<< std::endl;
	std::cout << "	bytesSent:	" << c.bytesSent <<")"<< std::endl;
}