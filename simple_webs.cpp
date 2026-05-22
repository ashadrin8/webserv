#include <iostream>
#include <sys/socket.h> //for socket(), bind(), accept() and constants
#include <netinet/in.h> //for sockaddr_in, AF_INET, port/address structures
#include <cstring>
#include <unistd.h>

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
	sockaddr_in address;
	//socket address (internet)
	//a struct with sin_family, sin_port, sin_addr
	memset(&address, 0, sizeof(address));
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
	while (true) {
		//the fd socket is a listening socket. now we need a client socket:
		sockaddr_in client_addr;
		socklen_t len = sizeof(client_addr);
		int client_fd = accept(fd, (sockaddr*)&client_addr, &len);
		//accept(listening socket, a pointer to a sockaddr structure, 
		//the size of the client address struct)
		//can be (fd, NULL, NULL) if we don't care about particular client data
		//accept finishes the tcp handshake and creates a connected socket
		//it pauses execution until a client connects and completes the handshake
		if (client_fd < 0)
			return -1;

		char buffer[1024];
		//recv (client socket, buffer to read into, max length to read, flags) 
		// - recieve a message from a socket (raw bytes from tcp stream)
		//might be part of a nessage, or multiple messages stuck together - whatever bytes available
		int bytes = recv(client_fd, buffer, 1024, 0);
		//returns the amount of data received
		if (bytes <= 0)
			close(client_fd);
		buffer[bytes] = '\0';

		char response[] = "HTTP/1.1 200 OK\r\n"
			"Content-Length: 10\r\n"
			"Content-Type: text/plain\r\n"
			"\r\n"
			"hi babes!\n";
		//send(client socket, response, length of response, flags)
		send(client_fd, response, strlen(response), 0);

		close(client_fd);
	}
	close(fd);
}
