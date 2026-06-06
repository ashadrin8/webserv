#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>//sockaddr_in, AF_INET, port/address structs
#include <arpa/inet.h>//inet_ntop, IP conversion
#include "Response.hpp"
#include <unistd.h>//close()
#include <poll.h>
#include <vector>

#define PORT 8080

int create_server_socket(int port)
{
	int server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (server_fd < 0)
	{
		perror("socket failed");
		return -1;
	}

	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(port);
	
	address.sin_addr.s_addr = INADDR_ANY;

	//sockopt?
	int opt = 1;
	if (setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
	{
		perror("setsockopt failed");
		close(server_fd);
		return -1;
	}

	if (bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
	{
		perror("bind failed");
		close(server_fd);
		return -1;
	}
	if (listen(server_fd, 10) < 0)//10 tries enough?
	{
		perror("we deaf");
		close(server_fd);
		return -1;
	}	
	return server_fd;
}
// Print socket IP:port with just its fd
void print_socket(int sfd)
{
	sockaddr_in actual_address{};
	socklen_t len = sizeof(actual_address);
	if (getsockname(sfd, reinterpret_cast<sockaddr*>(&actual_address), &len) != 0)
		perror("print: no socket?");

	char ip[INET_ADDRSTRLEN];
	inet_ntop(AF_INET, &actual_address.sin_addr, ip, sizeof(ip));

	std::cout << "sfd:		" << sfd << std::endl;
	std::cout << "IP:		" << ip << ":" << ntohs(actual_address.sin_port) << std::endl;
	// std::cout << "sin_family:	" << actual_address.sin_family << std::endl;
}
template <typename T>
void printSocketVector(const std::vector<T>& vec)
{
	std::cout << "*** Socket Vector ***" << std::endl;
	std::cout << "{";
	// for (typename std::vector<T>::const_iterator it = vec.begin(); it != vec.end(); it++)
	for (auto it = vec.begin(); it != vec.end(); it++)
	{
		// std::cout << *it << std::endl;
		// print_socket((*it).fd);
		std::cout << (*it).fd;
		if (it != vec.end() - 1)
			std::cout << ", ";
		}
		std::cout << "}" << std::endl;
}
void printPollREvents(short revents)
{
	std::cout << "revents: " << revents << " [";
	if (revents & POLLIN)
		std::cout << " POLLIN";
	if (revents & POLLOUT)
		std::cout << " POLLOUT";
	if (revents & POLLERR)
		std::cout << " POLLERR";
	if (revents & POLLHUP)
		std::cout << " POLLHUP";
	if (revents & POLLNVAL)
		std::cout << " POLLNVAL";
	std::cout << " ]" << std::endl;
}

int main()
{
	int server_fd = create_server_socket(PORT);
	if (server_fd < 0)
	{
		return 1;
	}
	// print_socket(server_fd);
	// std::cout << std::endl;

	std::vector<pollfd> fds;
	pollfd server_poll;
	server_poll.fd = server_fd;
	server_poll.events = POLLIN;
	server_poll.revents = 0;
	// std::cout << "fd:	" <<server_poll.fd << std::endl;
	// std::cout << "events:	" <<server_poll.events << std::endl;
	// std::cout << "revents:	" <<server_poll.revents << std::endl;
	fds.push_back(server_poll);
	// int request_counter = 1;

	while (true)
	{
		if (poll(&fds[0], fds.size(), -1) < 0)
		{
			perror("poll failed");
			break;
		}

		//loop tru the fd vector and check the revent values to figure out the next step
		for (size_t i = 0; i < fds.size(); ++i)
		{
			//RECIEVE PART - RECV
			if(fds[i].revents & POLLIN)
			{
				//if server_fd then it has to be a NEW client
				if (fds[i].fd == server_fd)
				{
					int client_fd = accept(server_fd, NULL, NULL);
					pollfd client_poll;

					client_poll.fd = client_fd;
					client_poll.events = POLLIN;
					client_poll.revents = 0;

					fds.push_back(client_poll);
					printSocketVector(fds);
				}
				// existing client sent request things
				else
				{
					char client_buffer[4200];
					std::cout << fds[i].fd << " asked for something" << std::endl;
					ssize_t buffer_size = sizeof(client_buffer);
					ssize_t n = recv(fds[i].fd, &client_buffer, buffer_size, 0);
					if (n > 0) //we got something
					{
						std::string chunk(client_buffer, n);
						std::cout << chunk << std::endl;
						
						//append
						//if full msg: parse, build response
						fds[i].events = POLLOUT;
						printSocketVector(fds);
					}
					else
					{
						// n == 0 - client closed connection
						std::cout << fds[i].fd << " closed" << std::endl;
						close(fds[i].fd);
						fds.erase(fds.begin() + i);
						--i;
						printSocketVector(fds);
						//TODO: FIGURE 
					}
				}
			}

			//SEND RESPONSE PART
			//TODO: NEED A CLIENT CLASS WITH BUFFER FOR BOTH IN AND OUT I THINK
			// do we need POLLERR and the others? I guess we do..
			// map with {fd: client}?
			if (fds[i].revents & POLLOUT)
			{
				Response result;
				result.version = "HTTP/1.1";
				result.status = 200;
				result.reason = "OK";
				result.headers["Content-Length"] = "10";
        		result.headers["Content-Type"] = "text/html";
				result.body = "hi babes!\n";

				std::string response = result.buildMeABuffer();

				// std::cout << fds[i].fd << ": POLLOUT" << std::endl;

				send(fds[i].fd, response.c_str(), response.size(), 0);
				close(fds[i].fd);
				// send()
			}

			// SOMETHING STINKS PART
			if (fds[i].revents & (POLLERR | POLLHUP | POLLNVAL))
			{

				if (fds[i].fd == server_fd)
				{
					std::cout << "Server socket error!" << std::endl;
					break;
				}

				std::cout << fds[i].fd << " is having a bad day" << std::endl;
				printPollREvents(fds[i].revents);
				close(fds[i].fd);
				fds.erase(fds.begin() + i);
				--i;
				printSocketVector(fds);
			}

		}

		// sockaddr_in client_addr;
		// socklen_t len = sizeof(client_addr);



		// int client_fd = accept(server_fd, reinterpret_cast<sockaddr*>(&client_addr), &len);
		// std::cout << "Accepted on fd:	" << client_fd << std::endl;
		// // print_socket(client_fd);
		// std::cout << "Request count:	" << request_counter++ << std::endl;
		// pollfd client_poll;
		// client_poll.fd = client_fd;
		// client_poll.events = POLLIN;
		// client_poll.revents = 0;
		// fds.push_back(client_poll);

		// printSocketVector(fds);
		// std::cout << std::endl;
		// // close(client_fd);

	}
	return 0;
}