#include "ServerConfig.hpp"

//either passed as an argument on a command line or as a default path
Config parseConfig() {
	Config config;

	std::ifstream file("./etc/complex_config.conf");
	if (!file) {
		throw ConfigException("couldn't open the configuration file");
	}
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty())
			continue;
		std::string trimmed = trim_spaces(line);
		if (trimmed == "server {") {
			ServerConfig server;
			parseServer(file, server);
			config.servers.push_back(server);
		}
	}
	return config;
}

void parseServer(std::ifstream& file, ServerConfig& config) {
	std::string line;
	std::string trimmed;

	while(std::getline(file, line)) {
		if (line.empty())
			continue;
		trimmed = trim_spaces(line);
		if (trimmed[0] == '#')
			continue;
		if (trimmed.compare(0, 9, "location ") == 0) {
			LocationConfig location;
			parseLocation(trimmed, location, file);
			config.locations.push_back(location);
			continue;
		}
		if (trimmed == "}")
			return ;
		parseDirective(trimmed, config);
	}
	throw ConfigException("incomplete config file");
}

void parseLocation(std::string location_line, LocationConfig& location, std::ifstream& file) {
	std::stringstream ss(location_line);
	std::string loc;
	std::string path;
	ss >> loc >> path;
	location.path = path;

	std::string line;
	std::string trimmed;
	while (std::getline(file, line)) {
		if (line.empty())
			continue;
		trimmed = trim_spaces(line);
		if (trimmed[0] == '#')
			continue;
		if (trimmed == "}")
			return;
		parseLocationDirective(trimmed, location);
	}
}

void parseLocationDirective(std::string line, LocationConfig& location) {
	if (line.back() == ';')
		line.erase(line.size() - 1);
	else 
		throw ConfigException("invalid file");

	std::string name;
	std::string value;
	std::stringstream ss(line);
	ss >> name;
	if (name == "methods") {
		while (ss >> value) 
			location.methods.push_back(value);
	}
	else
		ss >> value;
	if (name == "root")
		location.root = value;
	if (name == "autoindex") {
		if (value == "on")
			location.autoindex = true; 
	}
	if (name == "cgi") {
		if (value == "on")
			location.cgi = true;
	}
}

void parseDirective(std::string line, ServerConfig& config) {
	std::string name;
	std::string value;

	if (line.back() == ';')
		line.erase(line.size() - 1);
	else 
		throw ConfigException("invalid file");
	std::stringstream ss(line);

	ss >> name;
	if (name == "error_page") {
		int code;
		ss >> code >> value;
		config.error_pages[code] = value;
		return;
	}
	ss >> value;
	if (name == "listen")
		config.port = atoi(value.c_str());
	else if (name == "host")
		config.host = value;
	else if (name == "server_name")
		config.server_name = value;
	else if (name == "root")
		config.root = value;
	else if (name == "index")
		config.index = value;
	else if (name == "autoindex") {
		if (value == "on")
			config.autoindex = true;
	}
	else if (name == "client_max_body_size")
		config.client_max_body_size = atoi(value.c_str());
	else 
		throw ConfigException("unknown directive");
}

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