#include <iostream>
#include <sys/socket.h> //for socket(), bind(), accept() and constants
#include <netinet/in.h> //for sockaddr_in, AF_INET, port/address structures
#include <cstring>
#include <unistd.h>
#include <fstream> //for ifstream
#include "Request.hpp"
#include "Response.hpp"
#include "RequestHandling.hpp"
#include "HttpException.hpp"
#include "Config.hpp"
#include "WebServer.hpp"
#include "ListeningSocket.hpp"


int main() {
	Config config; 
	try {
	config = parseConfig();
	}
	catch (ConfigException &e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return -1;
	}

///////////////////////////////////// TEMPORARY SHAME /////////////////////////////////////
// I hope the future employers arent reading this...

//TODO: PARSING - Final Config structure, support multiple servers?
	Config fake;
	fake_config_B(fake);
	// fake_config_A_to_B(config, fake);
///////////////////////////////////////////////////////////////////////////////////////////
	
	try
	{
		EventLoop main_loop(fake);
		ListeningSocket* srv_1 = new ListeningSocket(fake.servers[0]);
		main_loop.add_socket(srv_1, POLLIN);
		main_loop.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}



	////// This all gets handled by the Socket/ListeningSocket/ClientSocket class
	
	// int fd = socket(AF_INET, SOCK_STREAM, 0);
	// if (fd < 0)
	// 	return -1; 


	// sockaddr_in address{};
	// address.sin_family = AF_INET;
	// address.sin_port = htons(config.port);
	// address.sin_addr.s_addr = INADDR_ANY;

	// bind(fd, (sockaddr *)&address, sizeof(address));

	// listen(fd, 10);
	// while (true) {
	// 	sockaddr_in client_addr{};
	// 	socklen_t len = sizeof(client_addr);
	// 	int client_fd = accept(fd, (sockaddr*)&client_addr, &len);
	// 	if (client_fd < 0)
	// 		return -1;

	// 	char buffer[1024];
	// 	int bytes = recv(client_fd, buffer, sizeof(buffer) - 1, 0);
	// 	if (bytes <= 0)
	// 		{ close(client_fd); continue; }
	// 	buffer[bytes] = '\0';
	// 	std::cout << buffer << std::endl;
		
	// 	Request req;
	// 	Response res;
	// 	try {
	// 		req.parse(buffer);
	// 	}
	// 	catch (const HttpException &e) {
	// 		std::cout << e.what() << std::endl;
	// 		//we don't know if req is parsed - so manually so far
	// 		res.version = "HTTP/1.1";
	// 		res.BadResponse(e.getErrCode());
	// 		std::string res_buffer = res.buildMeABuffer();
	// 		send(client_fd, res_buffer.c_str(), res_buffer.size(), 0);
	// 		close (client_fd);
	// 		continue ;
	// 	}
	// 	res = handleRequest(req);
	// 	std::string res_buffer = res.buildMeABuffer();
	// 	send(client_fd, res_buffer.c_str(), res_buffer.size(), 0);

	// 	close(client_fd);
	// }
	// close(fd);
}
