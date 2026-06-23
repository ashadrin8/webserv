#include <iostream>
#include <sys/socket.h>//getaddrinfo()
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


#define PORT 8080

int create_server_socket(int port)
{
	int server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (server_fd < 0)
	{
		std::cerr << "socket failed" << std::endl;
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
		std::cerr << "setsockopt failed" << std::endl;
		close(server_fd);
		return -1;
	}

	if (bind(server_fd, reinterpret_cast<sockaddr*>(&address), sizeof(address)) < 0)
	{
		std::cerr << "bind failed" << std::endl;
		close(server_fd);
		return -1;
	}
	if (listen(server_fd, 10) < 0)//10 tries enough?
	{
		std::cerr << "we deaf" << std::endl;
		close(server_fd);
		return -1;
	}	
	return server_fd;
}

// TODO get lenght value out of the headers
size_t get_content_length(std::string& headers)
{
	std::string key = "Content-Length:";
	std::string::size_type position = headers.find(key);//TODO: should parse case insensitive

	if (position == std::string::npos)
		return 0;

	position += key.length();
	size_t header_len = headers.size();

	while(position < header_len && (headers[position] == ' ' || headers[position] == '\t'))
		position++;
	

	size_t line_end = headers.find("\r\n", position);
	if (line_end == std::string::npos)
		line_end = header_len;

	std::string value = headers.substr(position, line_end - position);
	// std::cout << "CONTENT LENGTH: " << headers[position + 0] << std::endl;
	// std::cout << "CONTENT LENGTH: " << headers[position + 1] << std::endl;
	// std::cout << "CONTENT LENGTH: " << headers[position + 2] << std::endl;
	// std::cout << "CONTENT LENGTH: " << headers[position + 3] << std::endl;
	// std::cout << value << std::endl;

	// (void)headers;
	return strtoul(value.c_str(), NULL, 10);
}

bool request_complete(std::string& requestBuffer)
{
	std::string::size_type header_end = requestBuffer.find("\r\n\r\n");
	if (header_end == std::string::npos)
		return false;

	size_t body_start = header_end + 4;// + "\r\n\r\n"
	std::string headers = requestBuffer.substr(0, header_end);
	size_t content_length = get_content_length(headers);

	// std::cout << "Body_start: " << body_start << std::endl;
	// std::cout << "Content_len: " << content_length << std::endl;
	// std::cout << "Total request len: " << body_start + content_length << std::endl;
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

	std::cout << "Before polling:" << std::endl;
	print_poll_revents(fds);
	
	while (true)
	{
		if (poll(fds.data(), fds.size(), -1) < 0)//-1 wait for an fd indefinitely
		{
			std::cerr << "poll failed" << std::endl;
			break;
		}

		// std::cout << "POLL BREAKPOINT!" << std::endl;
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
						std::cerr << "accept failed" << std::endl;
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
					print_poll_revents(fds);
				}
				// existing client sent request things
				else
				{
					std::map<int, Client>::iterator it = clients.find(fd);
					if (it == clients.end())
					{
						std::cout << "Mark you are tripping, fd " << fd << " missing" << std::endl;
						// close_client();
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
							// disgustingly building the response
							Response response;
							response.version = "HTTP/1.1";
							response.status = 200;
							response.reason = "OK";
							response.headers["Content-Type"] = "text/plain";
							response.headers["Connection"] = "close";
							response.body = "hi babes!\n";
							response.headers["Content-Length"] = std::to_string(response.body.size());
							std::cout << response.body.size() << std::endl;
							
							curr_client.responseBuffer = response.buildMeABuffer();
							curr_client.bytesSent = 0;
							
							fds[i].events = POLLOUT;
							print_poll_revents(fds);
						}
						
						//append
						//if full msg: parse, build response
						// fds[i].events = POLLOUT;
						// printSocketVector(fds);
					}
					else if (bytes_recv == 0)
					{
						// n == 0 - client closed connection
						// std::cout << fds[i].fd << " closed" << std::endl;
						// close(fds[i].fd);
						// fds.erase(fds.begin() + i);
						// --i;

						std::cout << "client closed the connection breakpoint" << std::endl;
						print_poll_revents(fds);
						close_client(fds, clients, i);
						continue;
						// print_socket_vec(fds);
					}
					else
					{
						std::cout << "Error branch!" << std::endl;
						std::cout << strerror(errno) << std::endl;
						//recv returns -1 on a nonblocking socket instead of waiting for data to be availible
						if (errno == EAGAIN || errno == EWOULDBLOCK)//ignore the nonblocking errors
						{
							if (errno == EAGAIN)
								std::cout << "RECV: EAGAIN, continue";
							if (errno == EWOULDBLOCK)
								std::cout << "RECV: EWOULDBLOCK, continue";
							continue;
						}
						print_poll_revents(fds);
						close_client(fds, clients, i);
						continue;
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
				// print_map(clients);
				print_poll_revents(fds);
				close(fds[i].fd);
				fds.erase(fds.begin() + i);
				--i;
				// print_socket_vec(fds);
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

	// getaddrinfo()
	return 0;
}