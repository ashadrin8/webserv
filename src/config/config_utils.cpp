#include "ServerConfig.hpp"

void printConfig(Config& config) {
	for (size_t i = 0; i < config.servers.size(); i++)
	{
		const ServerConfig& server = config.servers[i];

		std::cout << "========== SERVER " << i + 1 << " ==========" << std::endl;
		std::cout << "listen: " << server.port << std::endl;
		std::cout << "host: " << server.host << std::endl;
		std::cout << "server_name: " << server.server_name << std::endl;
		std::cout << "root: " << server.root << std::endl;
		std::cout << "index: " << server.index << std::endl;
		std::cout << "client_max_body_size: " << server.client_max_body_size << std::endl;

		std::cout << "locations:" << std::endl;

		for (size_t j = 0; j < server.locations.size(); j++)
		{
			const LocationConfig& location = server.locations[j];

			std::cout << "  ---------- location " << j << " ----------" << std::endl;
			std::cout << "  path: " << location.path << std::endl;
			std::cout << "  root: " << location.root << std::endl;

			std::cout << "  methods: ";
			for (size_t k = 0; k < location.methods.size(); k++)
			{
				std::cout << location.methods[k];
				if (k + 1 < location.methods.size())
					std::cout << ", ";
			}
			std::cout << std::endl;

			std::cout << "  autoindex: ";
			if (location.autoindex)
				std::cout << "on";
			else
				std::cout << "off";
			std::cout << std::endl;

			std::cout << "  cgi: ";
			if (location.cgi)
				std::cout << "on";
			else
				std::cout << "off";
			std::cout << std::endl;
		}

		std::cout << std::endl;
	}
}