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


int main(int ac, char **av) {
	// Config config; 
	// try {
	// config = parseConfig();
	// }
	// catch (ConfigException &e) {
	// 	std::cerr << "Error: " << e.what() << std::endl;
	// 	return -1;
	// }
	(void)ac;
	(void)av;


	Config config;	

	try
	{
		fake_config_B(config);
		WebServer server(config);
		server.init();
		server.printListeners();
		server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

}
