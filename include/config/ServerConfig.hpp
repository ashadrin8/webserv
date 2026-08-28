#pragma once

# include <string>
# include <iostream>
# include <fstream>
# include <sstream>
# include <vector>
# include <map>

# include "utils.hpp"

// enum Method {
// 	GET,
// 	POST,
// 	DELETE
// };

struct RedirectConfig {
	int							code = 0;
	std::string 				new_path;
};

struct LocationConfig {
	std::string path;
	std::string root;
	std::vector<std::string> methods;
	bool autoindex = false;
	RedirectConfig redirect;
	bool cgi = false;
};

struct ServerConfig {
	int port = 8080;
	std::string host;
	std::string server_name;
	std::string root;
	std::string index;
	int client_max_body_size = 1024*1024; //1MB
	bool autoindex = false;
	std::map<int, std::string> error_pages;
	std::vector<LocationConfig> locations;
};

class ConfigException : std::exception {
	private:
		std::string _message;
	public:
		ConfigException(std::string msg) : _message(msg) {};
		const char* what() const throw() {return _message.c_str();};
};

struct Config {
	std::vector<ServerConfig> servers;
};

void parseServer(std::ifstream& file, ServerConfig& config);
void parseLocation(std::string line, LocationConfig& location, std::ifstream& file);
void parseDirective(std::string line, ServerConfig& config);
void parseLocationDirective(std::string line, LocationConfig& location);
Config parseConfig();
void printConfig(Config& config);