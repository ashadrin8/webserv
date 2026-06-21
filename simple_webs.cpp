#include <iostream>
#include <sys/socket.h> //for socket(), bind(), accept() and constants
#include <netinet/in.h> //for sockaddr_in, AF_INET, port/address structures
#include <cstring>
#include <unistd.h>
#include <fstream> //for ifstream
#include <poll.h>
#include "Request.hpp"

int main() {
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd < 0)
		return -1; 
	//opening a socket - creating a networking endpoint
	//one can use for tcp communication
	//socket(internet protocol family, TCP/UDP, protocol)
	//1 is usually AF_INET (for IPv4 networking)
	//2 is SOCK_STREAM (for TCP as a stream of bytes)
	//3 can be default (0)
	//  we now have a "floating" tcp socket inside the kernel

	// data about the connection:
	sockaddr_in address{};
	//socket address (internet)
	//a struct with sin_family, sin_port, sin_addr
	// memset(&address, 0, sizeof(address));
	//address system - IPv4:
	address.sin_family = AF_INET;
	//the port number:
	address.sin_port = htons(8080);
	// (8080 - basic testing server, htons - converting the number
	//into network byte order)
	// IP address accepting connection on all network interfaces:
	address.sin_addr.s_addr = INADDR_ANY;
	//sin_addr is another struct storing the ip
	//attaching the socket to the address we've described:
	bind(fd, (sockaddr *)&address, sizeof(address));
	//reinterpret_cast<sockaddr*>(&address) is better, c cast is traditional though
	
	//listen(fd, backlog) - turning into a server socket,
	// opening to incoming tcp connections and queueing them (backlog - the length of the queue)
	listen(fd, 10);

	struct pollfd pfds[1024];
	pfds[0].fd = fd;
	pfds[0].events = POLLIN;
	nfds_t nfds = 1;
	int event_num;


// 	while (true)
// {
//     poll()

//     if listening socket is ready:
//         accept new client
//         add client to pfds[]

//     if client socket is ready:
//         recv()
//         send()
//         maybe close + remove from pfds[]
// }
	while (true) {
		//first establishing polling, then looking for clients
		event_num = poll(pfds, nfds, -1);
		int client_fd = 0;
		//might be multiple flags, so we're only checking if pollin is present
		if (pfds[0].revents & POLLIN) {
			//the fd socket is a listening socket. now we need a client socket:
			sockaddr_in client_addr{};
			socklen_t len = sizeof(client_addr);
			client_fd = accept(fd, (sockaddr*)&client_addr, &len);
			//accept(listening socket, a pointer to a sockaddr structure, 
			//the size of the client address struct)
			//can be (fd, NULL, NULL) if we don't care about particular client data
			//accept finishes the tcp handshake and creates a connected socket
			//it pauses execution until a client connects and completes the handshake
			if (client_fd < 0)
				return -1;
			pfds[nfds].fd = client_fd;
			pfds[nfds].events = POLLIN;
			nfds++;
		}
		for (nfds_t i = 1; i < nfds; i++) {
			if (pfds[i].revents & POLLIN) {
				client_fd = pfds[i].fd;
				char buffer[1024];
					std::string client_buffer;
					//recv (client socket, buffer to read into, max length to read, flags) 
					// - recieve a message from a socket (raw bytes from tcp stream)
					//might be part of a nessage, or multiple messages stuck together - whatever bytes available
					int bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
					//returns the amount of data received
					if (bytes <= 0)
						{ close(client_fd); continue; }
					buffer[bytes] = '\0';
					std::cout << buffer << std::endl;

					Request request;
					try {
						request.parse(buffer);
					}
					catch (const std::exception &e) {
						std::cout << e.what() << std::endl;
						continue ;
					}
					std::string header;
					if (request.method == GET) {
						//ifstream, input file stream - a class with reading methods
						if (strstr(buffer, "ballet")) {
							std::ifstream file("ballet.jpg", std::ios::binary);
							std::string body((std::istreambuf_iterator<char>(file)),
								std::istreambuf_iterator<char>());
							header =
								"HTTP/1.1 200 OK\r\n"
								"Content-Type: image/jpg\r\n"
								"Content-Length: " + std::to_string(body.size()) + "\r\n"
								"\r\n";
							send(client_fd, header.c_str(), header.size(), 0);
							send(client_fd, body.c_str(), body.size(), 0);
						}
						if (strstr(buffer, "favicon")) {
							std::ifstream file("favicon.ico", std::ios::binary);
							std::string body((std::istreambuf_iterator<char>(file)),
								std::istreambuf_iterator<char>());
							header =
								"HTTP/1.1 200 OK\r\n"
								"Content-Type: image/x-icon\r\n"
								"Content-Length: " + std::to_string(body.size()) + "\r\n"
								"\r\n";
							send(client_fd, header.c_str(), header.size(), 0);
							send(client_fd, body.c_str(), body.size(), 0);
						}
						if (strstr(buffer, "castaways")) {
							std::ifstream file("castaways.mp3", std::ios::binary);
							std::string body((std::istreambuf_iterator<char>(file)),
								std::istreambuf_iterator<char>());
							header =
								"HTTP/1.1 200 OK\r\n"
								"Content-Type: audio/mpeg\r\n"
								"Content-Length: " + std::to_string(body.size()) + "\r\n"
								"\r\n";
							send(client_fd, header.c_str(), header.size(), 0);
							if (send(client_fd, body.c_str(), body.size(), 0) < 0)
								std::cout << "couldn't send the song" << std::endl;
							std::cout << "BODY SIZE: " << body.size() << std::endl;
						}
						//else {
							std::ifstream file("index.html", std::ios::binary);
							if (!file) {
								header = "HTTP/1.1 404 Not Found\r\n"
								"Content-Length: 0\r\n"
								"\r\n";
								send(client_fd, header.c_str(), header.size() - 1, 0);
								close(client_fd);
								continue;
							}
							std::string body((std::istreambuf_iterator<char>(file)),
									std::istreambuf_iterator<char>());
							header =
								"HTTP/1.1 200 OK\r\n"
								"Content-Type: text/html\r\n"
								"Content-Length: " + std::to_string(body.size()) + "\r\n"
								"\r\n";
							send(client_fd, header.c_str(), header.size(), 0);
							send(client_fd, body.c_str(), body.size(), 0);
						//}
					}
					if (request.method == POST) {
						std::string body = "good to hear!\n";
						header = "HTTP/1.1 200 OK\r\n"
							"Content-Type: text/plain; charset=utf-8\r\n"
							"Content-Length: " + std::to_string(body.size()) + "\r\n"
							"Connection: close\r\n"
							"\r\n";
			
						send(client_fd, header.c_str(), header.size(), 0);
						send(client_fd, body.c_str(), body.size(), 0);
					}
					if (request.method == DELETE) {
						// std::string request(buffer);
						// size_t start = request.find(' ') + 1;
						// size_t end = request.find(' ', start);
						// std::string path = request.substr(start, end - start);
						// std::string fullPath = "." + path;
						// int result = std::remove(fullPath.c_str());
						header =
								"HTTP/1.1 204 No Content\r\n"
								"Connection: close\r\n"
								"\r\n";
						send(client_fd, header.c_str(), header.size(), 0);
					}
				}
			}
			//manage dead fds?
		}
	//cloing all client fds
	close(fd);
}
