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

//VALID REDIRECT CODES
static const std::vector<int> allowed_redirect_codes = {
	301,
	302,
	303,
	307,
	308
};

struct ReturnConfig {
	int							code = 0;
	std::string					message;
	bool						is_redirect = 0;
	std::string 				new_path;
	bool						enabled = false;
};

struct LocationConfig {
	std::string					path;
	std::string					root;
	std::vector<std::string>	methods;	
	bool 						autoindex = false;
	ReturnConfig				return_dir;
	bool 						cgi = false; //too little?
};

struct ServerConfig {
	int 						port;
	std::string 				host;
	std::vector<std::string>	server_names;
	std::string 				root;
	std::string 				index;
	size_t						client_max_body_size;
	bool 						autoindex;
	ReturnConfig				return_dir;

	std::map<int, std::string> 	error_pages;
	std::vector<LocationConfig> locations;

	//default constructor for an empty server
	ServerConfig()
		:port(8080),
		host(""),//empty, because 0.0.0.0 is only wildcard for ipv4; create_candidates() fills it
		root("./public"),
		index("index.html"),
		client_max_body_size(1024*1024),
		autoindex(false)
		//do we also need a return directive here?
	{
	}
};

class ConfigException : public std::exception {
	private:
		std::string _message;
	public:
		ConfigException(std::string msg)
		{
			std::ostringstream stream;
			stream << msg;
			_message = stream.str();
		};
		ConfigException(std::string msg, size_t line)
		{
			std::ostringstream stream;
			stream << "Line:" << line << "; " << msg;
			_message = stream.str();
		};
		ConfigException(std::string msg, std::string expected, size_t line)
		{
			std::ostringstream stream;
			stream << "Line:" << line << "; " << msg << "; Expected: " << expected << "; ";
			_message = stream.str();
		};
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