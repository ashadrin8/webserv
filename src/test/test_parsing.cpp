#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>

#include <WebServer.hpp>
#include <Parser.hpp>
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
		// server.printListeners();
		printConfig(conf);
		// server.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}
	
	return 0;
}