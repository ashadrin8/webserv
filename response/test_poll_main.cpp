#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h> //sockaddr_in, AF_INET, port/address structs
#include <arpa/inet.h>	//inet_ntop, IP conversion
#include "Response.hpp"

#define PORT 8080

void printSocket(sockaddr_in& socket)
{

	char ip[INET_ADDRSTRLEN];//addrstrlen = 16, 0000.0000.0000.0000
	inet_ntop(AF_INET, &socket.sin_addr, ip, sizeof(ip));//network bits to presentation format

	std::cout << "sin_ip with inet_ntop:	" << ip << std::endl;
	std::cout << "sin_addr:	" << socket.sin_addr.s_addr << std::endl;
	std::cout << "sin_family:	" << socket.sin_family << std::endl;
	std::cout << "sin_port:	" << ntohs(socket.sin_port) << std::endl;
	std::cout << "sin_zero:	";
	for (unsigned char c : socket.sin_zero)
	{
		std::cout << static_cast<int>(c) << " ";
	}
	std::cout << std::endl;
}
//IPv4, upgrade to 6 later?
//getaddrinfo() to fill?
int create_server_socket(int port)
{
	// Create socket
	int server_fd = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);//AF_INET - IPv4, SOCK_STREAM - reliable byte stream, 0 - IPPROTO_TCP 
	
	// sockaddr_storage instead of sockaddr_in for IPv6?
	// Prepare address struct:
	// family: IPv4 or IPv6
	// port - host to network short - host can be different endiannes so you always use networks endiannes cuz its always the same
	// sin_addr.s_addr = address struct with uint32_t for network address 0.0.0.0 I guess? INADDR_ANY = 0 - listens to everything?
	sockaddr_in s_address;
	s_address.sin_family = AF_INET;
	s_address.sin_port = htons(port);
	s_address.sin_addr.s_addr = INADDR_ANY;
	//socket: 0.0.0.0:8080

	// Bind socket created to the address that was prepped
	bind(server_fd, reinterpret_cast<sockaddr*>(&s_address), sizeof(s_address));

	return server_fd;
}

int main(void)
{

	int server_fd = create_server_socket(PORT);
	std::cout << server_fd;


	// int fd = socket(AF_INET, SOCK_STREAM, 0);//AF_INET - IPv4, SOCK_STREAM - reliable byte stream, 0 - IPPROTO_TCP 
	// std::cout << "AF_INET:	" << AF_INET << std::endl;
	// std::cout << "SOCK_STREAM:	" << SOCK_STREAM << std::endl;
	// std::cout << "socket fd:	" << fd << std::endl;

	//ADDRESS STORAGE - when you have no idea what type is coming in IPv4 or 6
	// sockaddr_storage storage;
	// std::cout << "ss_family:	" << storage.ss_family << std::endl;
	// std::cout << "ss_align:	" << storage.__ss_align << std::endl;
	// std::cout << "ss_padding:	" << storage.__ss_padding << std::endl;
	// std::cout << std::endl;
	
	sockaddr_in socket_addr_1{AF_INET, htons(8080), INADDR_ANY, 0};
	sockaddr_in socket_addr_2{AF_INET, htons(8080), {INADDR_ANY}, {0}};
	// sockaddr_in socket_address{AF_INET, htonl(INADDR_ANY), htons(8080), 0};
	// socket_address.sin_family = AF_INET;
	// socket_address.sin_port = htons(8080);//store 8080 in network byte order
	// socket_address.sin_addr.s_addr = INADDR_ANY;
	printSocket(socket_addr_1);
	printSocket(socket_addr_2);

	// std::cout << "sin_addr:	" << socket_address.sin_addr.s_addr << std::endl;
	// std::cout << "sin_family:	" << socket_address.sin_family << std::endl;
	// std::cout << "sin_port:	" << ntohs(socket_address.sin_port) << std::endl;
	// std::cout << "sin_zero:	" << socket_address.sin_zero << std::endl;

	// listen();
	// accept();
	// recv();
	// send();

	return 0;
}