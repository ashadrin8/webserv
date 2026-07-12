#pragma once

# include <string>
# include <iostream>
# include <fstream>
# include <sstream>

# include "utils.hpp"

struct Config {
	int port;
	std::string host;
	std::string root;
	std::string index;
};

class ConfigException : std::exception {
	private:
		std::string _message;
	public:
		ConfigException(std::string msg) : _message(msg) {};
		const char* what() const throw() {return _message.c_str();};
};

void parseServer(std::ifstream& file, Config& config);
void parseDirective(std::string line, Config& config);
Config parseConfig();