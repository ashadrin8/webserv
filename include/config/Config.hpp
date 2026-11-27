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
	bool						is_redirect = false;
	std::string 				new_path;
	bool						enabled = false;
};

struct LocationConfig {
	bool						is_regex = false;
	std::string					path;
	std::string					root;
	std::vector<std::string>	methods;	
	bool 						autoindex = false;
	ReturnConfig				return_dir;
	bool 						cgi = false; //too little?
	bool						upload = false;

	std::string 				index;
	size_t						client_max_body_size;
	std::map<int, std::string>	error_pages;
};

struct ServerConfig {
	int 						port;
	std::string 				host;
	std::vector<std::string>	server_names;
	std::string 				root;
	std::string 				index;
	bool 						autoindex;
	size_t						client_max_body_size;
	ReturnConfig				return_dir;
	
	// MARKED ;)
	// added so we can select them server wide instead of just location wide like before
	// at best we had '/' location as a "server-wide"..
	std::vector<std::string>	methods;
	bool						cgi; // probably needs more, added for the same reason as methods

	
	std::map<int, std::string> 	error_pages;
	std::vector<LocationConfig> locations;

	std::map<std::string, std::string> cgi_interpreters;

	//default constructor for an empty server
	ServerConfig()
		:port(8080),
		host(""),//empty, because 0.0.0.0 is only wildcard for ipv4; create_candidates() fills it
		root("./public"),
		index("index.html"),
		autoindex(false),
		// client_max_body_size(1024*1024),
		client_max_body_size(200000000), //for the tester
		cgi(false)
		//do we also need a return directive here?
{
	//Default methods that get overwritten in parsing
	methods = {"GET", "POST", "DELETE"};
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


void printConfig(Config& config);