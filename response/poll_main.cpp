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
	int opt = 1;//opt = just a flag setsockopt reads, needs a raw address to the flag instead of the actual value... :(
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
// TODO get lenght value out of the headers
size_t get_content_length(std::string& headers)
{
	// std::string key = "Content-Length:";
	// std::string::size_type position = headers.find(key);
	(void)headers;
	return 0;
}

bool request_complete(std::string& requestBuffer)
{
	std::string::size_type header_end = requestBuffer.find("\r\n\r\n");
	if (header_end == std::string::npos)
		return false;

	size_t body_start = header_end + 4;// + "\r\n\r\n"
	std::string headers = requestBuffer.substr(0, header_end);
	size_t content_length = get_content_length(headers);

	return (requestBuffer.size() >= body_start + content_length);
}

int main()
{
	int server_fd = create_server_socket(PORT);
	if (server_fd < 0)
	{
		return 1;
	}

	std::vector<pollfd> fds;
	std::map<int, Client> clients;

	pollfd server_poll;
	server_poll.fd = server_fd;
	server_poll.events = POLLIN;
	server_poll.revents = 0;
	fds.push_back(server_poll);

	while (true)
	{
		if (poll(&fds[0], fds.size(), -1) < 0)//-1 wait for an fd indefinitely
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
				int fd = fds[i].fd;

				//if server_fd then it has to be a NEW client
				if (fd == server_fd)
				{
					int client_fd = accept(server_fd, NULL, NULL);
					if (client_fd < 0)
					{
						perror("accept failed");
						continue;
					}
					std::cout << "Accepted client fd " << client_fd << std::endl;
					
					//Store in the map{fd: Client(client_fd)};
					clients[client_fd] = Client(client_fd);

					// Create pollfd for the client - stored in vector<pollfd> fds;
					pollfd client_poll;
					client_poll.fd = client_fd;
					client_poll.events = POLLIN;
					client_poll.revents = 0;
					fds.push_back(client_poll);//add to Pollvector
					// printSocketVector(fds);
				}
				// existing client sent request things
				else
				{
					std::map<int, Client>::iterator it = clients.find(fd);
					if (it == clients.end())
					{
						std::cout << "Mark you are tripping, fd " << fd << " missing" << std::endl;
						// closeClient(); TODO
						continue;
					}

					Client& curr_client = it->second;
					char buffer[4200];
					ssize_t bytes_recv = recv(fd, &buffer, sizeof(buffer), 0);

					if (bytes_recv > 0) //we got something
					{
						curr_client.requestBuffer.append(buffer, bytes_recv);
						std::cout << "Recieved " << bytes_recv << " bytes from fd " << fd << std::endl;
						std::cout << "Current string: " << curr_client.requestBuffer << std::endl;
						
						if (request_complete(curr_client.requestBuffer))
						{
							Response response;
							// disgustingly building the response
							response.version = "HTTP/1.1";
							response.status = 200;
							response.reason = "OK";
							response.headers["Content-Length"] = "10";
							response.headers["Content-Type"] = "text/plain";
							response.headers["Connection"] = "close";
							response.body = "hi babes!\n";
							
							curr_client.responseBuffer = response.buildMeABuffer();
							curr_client.bytesSent = 0;
							
							fds[i].events |= POLLOUT;
						}
						
						//append
						//if full msg: parse, build response
						// fds[i].events = POLLOUT;
						// printSocketVector(fds);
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
				int fd = fds[i].fd;
				std::map<int, Client>::iterator it = clients.find(fd);
				Client& curr_client = it->second; 

				send(fds[i].fd, curr_client.responseBuffer.c_str(), curr_client.responseBuffer.size(), 0);
				// close(fds[i].fd);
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