#include "WebServer.hpp"
#include "Config.hpp"

// void printConfig(Config& config) {
// 	for (size_t i = 0; i < config.servers.size(); i++)
// 	{
// 		const ServerConfig& server = config.servers[i];

// 		std::cout << "========== SERVER " << i + 1 << " ==========" << std::endl;
// 		std::cout << "listen: " << server.port << std::endl;
// 		std::cout << "host: " << server.host << std::endl;
// 		std::cout << "server_name: " << server.server_name << std::endl;
// 		std::cout << "root: " << server.root << std::endl;
// 		std::cout << "index: " << server.index << std::endl;
// 		std::cout << "client_max_body_size: " << server.client_max_body_size << std::endl;

// 		std::cout << "locations:" << std::endl;

// 		for (size_t j = 0; j < server.locations.size(); j++)
// 		{
// 			const LocationConfig& location = server.locations[j];

// 			std::cout << "  ---------- location " << j << " ----------" << std::endl;
// 			std::cout << "  path: " << location.path << std::endl;
// 			std::cout << "  root: " << location.root << std::endl;

// 			std::cout << "  methods: ";
// 			for (size_t k = 0; k < location.methods.size(); k++)
// 			{
// 				std::cout << location.methods[k];
// 				if (k + 1 < location.methods.size())
// 					std::cout << ", ";
// 			}
// 			std::cout << std::endl;

// 			std::cout << "  autoindex: ";
// 			if (location.autoindex)
// 				std::cout << "on";
// 			else
// 				std::cout << "off";
// 			std::cout << std::endl;

// 			std::cout << "  cgi: ";
// 			if (location.cgi)
// 				std::cout << "on";
// 			else
// 				std::cout << "off";
// 			std::cout << std::endl;
// 		}

// 		std::cout << std::endl;
// 	}
// }

ServerConfig fill_config(int port, std::string host, std::string server_name)
{
	ServerConfig result{};
	result.host = host;
	result.port = port;
	result.server_name = server_name;

	return result;
}


int main()
{
	Config test_config;

	
	test_config.servers.push_back(fill_config(8080, "0.0.0.0", "candy.com"));
	test_config.servers.push_back(fill_config(8080, "0.0.0.0", "cake.com"));
	test_config.servers.push_back(fill_config(8080, "::", "candy.com"));
	test_config.servers.push_back(fill_config(8080, "::", "corn.com"));
	printConfig(test_config);


	try
	{
		WebServer srv_1(test_config);

	}
	catch (const std::exception& e)
	{
		std::cerr << e.what() << std::endl;
	}

	return 0;
}