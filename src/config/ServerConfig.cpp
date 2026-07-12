#include "ServerConfig.hpp"

//either passed as an argument on a command line or as a default path
Config parseConfig() {
	Config config;

	std::ifstream file("./etc/webserv.conf");
	if (!file) {
		throw ConfigException("couldn't open the configuration file");
	}
	std::string line;
	while (std::getline(file, line)) {
		if (line.empty())
			continue;
		std::string trimmed = trim_spaces(line);
		if (trimmed == "server {")
			parseServer(file, config);
	}
	return config;
}

void parseServer(std::ifstream& file, Config& config) {
	std::string line;
	std::string trimmed;

	while(std::getline(file, line)) {
		if (line.empty())
			continue;
		trimmed = trim_spaces(line);
		if (line[0] == '#')
			continue;
		if (trimmed == "}")
			return ;
		parseDirective(trimmed, config);
	}
	throw ConfigException("incomplete config file");
}

void parseDirective(std::string line, Config& config) {
	std::string name;
	std::string value;

	if (line.back() == ';')
		line.erase(line.size() - 1);
	else 
		throw ConfigException("invalid file");
	std::stringstream ss(line);

	ss >> name >> value;
	if (name == "listen")
		config.port = atoi(value.c_str());
	else if (name == "host")
		config.host = value;
	else if (name == "root")
		config.root = value;
	else if (name == "index")
		config.index = value;
	else 
		throw ConfigException("unknown directive");
}