#include <iostream>
#include <sys/socket.h> //for socket(), bind(), accept() and constants
#include <netinet/in.h> //for sockaddr_in, AF_INET, port/address structures
#include <cstring>
#include <unistd.h>
#include <fstream> //for ifstream
#include "Request.hpp"
#include "Response.hpp"

int main() {
	int fd = socket(AF_INET, SOCK_STREAM, 0);
	if (fd < 0)
		return -1; 

	sockaddr_in address{};
	address.sin_family = AF_INET;
	address.sin_port = htons(8080);
	address.sin_addr.s_addr = INADDR_ANY;

	bind(fd, (sockaddr *)&address, sizeof(address));

	listen(fd, 10);
	while (true) {
		sockaddr_in client_addr{};
		socklen_t len = sizeof(client_addr);
		int client_fd = accept(fd, (sockaddr*)&client_addr, &len);
		if (client_fd < 0)
			return -1;

		char buffer[1024];
		int bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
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
		if (request.path == "/")
			request.path = "/index.html";
		std::string path = "." + request.path;


		std::ifstream file(path, std::ios::binary);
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
			Response r;
			std::string response = r.GoodResponse(request, body);
			send(client_fd, response.c_str(), response.size(), 0);

		close(client_fd);
	}
	close(fd);
}
