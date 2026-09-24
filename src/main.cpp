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


int main(int ac, char** av)
{
	if (ac != 2)
	{
		std::cerr << "Missing config" << std::endl;
		return -1;
	}

	std::ifstream file(av[1]);
	if(!file)
		throw std::runtime_error("Couldnt open file");

	try
	{
		// Parse
		Parser a(file);
		// a.printTokens();
		Config conf = a.parseConfig();

		// Build and run server
		WebServer server(conf);
		server.init();
		server.printListeners();
		printConfig(conf);
		server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
	
	return 0;
}
