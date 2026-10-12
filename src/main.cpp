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

#include "WebServer.hpp"
#include "Parser.hpp"
#include "Config.hpp"


int main(int argc, char** argv)
{
	if (argc > 2) {
		std::cerr << "Too many configs" << std::endl;
		return -1;
	}

	std::string filepath;
	if (argc == 1)
		filepath = "etc/webserv.conf";
	else
		filepath = argv[1];
	std::ifstream file(filepath);
	if(!file)
		throw std::runtime_error("Couldnt open file");
	try
	{
		// Parse
		Parser parser(file);
		// a.printTokens();
		Config config = parser.parseConfig();

		WebServer server(config);
		server.init();
		// server.printListeners();
		// printConfig(config);
		server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
	
	return 0;
}
