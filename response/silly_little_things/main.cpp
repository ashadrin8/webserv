#include <iostream>
#include <sys/socket.h> //for socket(), bind(), accept() and constants
#include <netinet/in.h> //for sockaddr_in, AF_INET, port/address structures
#include <cstring>
#include <unistd.h>
#include "Response.hpp"

int main() {
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd < 0)
		return -1; 
	sockaddr_in address;
	memset(&address, 0, sizeof(address));
	address.sin_family = AF_INET;
	address.sin_port = htons(8080);
	address.sin_addr.s_addr = INADDR_ANY;
	bind(fd, (sockaddr *)&address, sizeof(address));
	listen(fd, 10);
	while (true) {
		sockaddr_in client_addr;
		socklen_t len = sizeof(client_addr);
		int client_fd = accept(fd, (sockaddr*)&client_addr, &len);
		if (client_fd < 0)
			return -1;

		char buffer[1024];
		int bytes = recv(client_fd, buffer, 1024, 0);
		if (bytes <= 0)
			close(client_fd);
		buffer[bytes] = '\0';


        //gets built by the 
        Response result;

        // disgustingly building the response
        result.version = "HTTP/1.1";
        result.status = 200;
        result.reason = "OK";
        result.headers["Content-Length"] = "10";
        result.headers["Content-Type"] = "image/png";
        result.body = "hi babes!\n";

        //
		std::string response = result.buildMeABuffer();
        // "HTTP/1.1 200 OK\r\n"
		// 	"Content-Length: 10\r\n"
		// 	"Content-Type: text/plain\r\n"
		// 	"\r\n"
		// 	"hi babes!\n";
		send(client_fd, response.c_str(), response.size(), 0);

		close(client_fd);
	}
	close(fd);
}
