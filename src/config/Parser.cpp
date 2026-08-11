#include "Parser.hpp"
#include "Config.hpp"
#include <arpa/inet.h>

Parser::Parser(const std::vector<Token>& tokens)
:_tokens(tokens), _current(0)
{
};

const std::vector<Token>& Parser::getTokensVec() const
{
	return _tokens;
}

bool Parser::atEnd() const
{
	if (_current >= _tokens.size())
		return true;
	return false;
}

void Parser::advance()
{
	if (!atEnd())
		_current++;
}

 const Token& Parser::currentToken() const
 {
	if (atEnd())
		throw ConfigException("unexpected end of config", currentLine());
	return _tokens[_current];
 }

//Consumes the expected token based on the input
void Parser::expect(const std::string& expected)
{
	if (atEnd())
		throw ConfigException("expected '" + expected + "', but its missing", currentToken()._line);

	if (currentToken()._value != expected)
		throw ConfigException("expected '" + expected + "', got '" + currentToken()._value + "'", currentToken()._line);

	advance();//consume the token
}
size_t Parser::currentLine() const
{
	if(!atEnd())//if not at the end
		return currentToken()._line;
	if(!_tokens.empty())//if vector isnt empty and at the end
		return (_tokens.back()._line);//return last
	throw std::runtime_error("Empty Token vector");//empty vector	
}

Token Parser::consumeWordToken()
{
	if (atEnd())
		throw ConfigException("unexpected end of configuration", currentLine());
	if (currentToken()._type != WORD)
	{
		std::string message;
		message = "expected a value, got: '" + currentToken()._value + "'";
		throw ConfigException(message, currentLine());
	}
	
	Token token = currentToken();
	advance();
	return token;
}

Config	Parser::parseConfig()
{
	Config config;

	while(!atEnd())
	{
		if (currentToken()._value == "server")
			config.servers.push_back(parseServer());
		else
		{
			// std::cout << "parseConfig()" << std::endl;
			throw ConfigException("Unexpected token at top level: \"" + currentToken()._value + "\"" , "server or EOF", currentLine());
		}
	}

	if (config.servers.empty())
		throw ConfigException("Config must contain a server block", "server", 1);
	return config;
}



ServerConfig Parser::parseServer()
{
	expect("server");
	expect("{");

	ServerConfig server;

	while(!atEnd() && currentToken()._value != "}")
	{
		if (currentToken()._value == "location")
			server.locations.push_back(parseLocation());//start parsing Location
		else
			parseServerDirective(server);

		// std::cout << currentToken()._value << std::endl;
		// advance();
	}
	expect("}");
	return server;
}


void Parser::printServerDirective(ServerConfig& server)
{
	std::cout << "Port:			" << server.port << std::endl;
	std::cout << "Host:			" << server.host << std::endl;
	std::cout << "Srv_name:		" << server.server_name << std::endl;
	std::cout << "root:			" << server.root << std::endl;
	std::cout << "index:			" << server.index << std::endl;
	std::cout << "client_max_body_size:	" << server.client_max_body_size << std::endl;
	std::cout << "autoindex:		" << server.autoindex << std::endl;
	std::cout << "error_pages.size():	" << server.error_pages.size() << std::endl;
	std::cout << "locations.size():	" << server.locations.size() << std::endl;
}

// int Parser::parsePort(const Token& token) const
// {
// 	std::string value = token._value;

// 	// Check if only digits 
// 	for (size_t i = 0; i < value.size(); ++i)
// 	{
// 		std::cout << value[i];
// 		if (value[i] > '9' || value[i] < '0')
// 		{
// 			throw ConfigException("Invalid Port Number: can only contain positive digits", token._line);
// 		}
// 	}

// 	//Check Range
// 	int port = stoi(value);
// 	if (port < 1 || port > 65535)
// 		throw ConfigException("Invalid Port Number: must be between 1 and 65535", token._line);
// 	return (port);
// }

void Parser::parseServerDirective(ServerConfig& server)
{
	const Token&	token = consumeWordToken();
	std::string		value = token._value;
	size_t			line = token._line;

	if (value == "listen")
		parseListenDirective(server);
	else if (value == "server_name")
		parseServerNameDirective(server);
	else if (value == "root")
		parseRootDirective(server);
	else if (value == "index")
		parseIndexDirective(server);
	else if (value == "client_max_body_size")
		parseMaxBodySizeDirective(server);
	else if (value == "error_page")
		parseErrorPageDirective(server);
	else
	{
		std::cout << "currentToken: " << currentToken()._value << std::endl;  
		throw ConfigException("uknown server directive", line);
	}
	}


void Parser::parseListenDirective(ServerConfig& server)
{
	// if (atEnd())
	// 	throw ConfigException("Missing token after listen", currentLine());

	const Token& token = consumeWordToken();
	// if(token._type != WORD)
	// 	throw ConfigException("Missing token after listen", "Port Number", token._line);

	ListenAddress address = parseListenAddress(token);
	expect(";");

	server.port = address.port;
	server.host = address.host; 
}
ListenAddress Parser::parseListenAddress(const Token& token)
{
	ListenAddress	result;
	std::string		value = token._value;
	std::string		portString;
	size_t			line = token._line;

	if(value.empty())
		throw ConfigException("Empty listen value", line);
	


	if (value[0] == '[')
	{
		size_t closing_bracket = value.find(']');

		// []:8080 check
		if (closing_bracket == 1)
			throw ConfigException("Empty IPv6 address", line);

		// [:::8080
		if (closing_bracket == std::string::npos)
			throw ConfigException("Missing ']' in IPv6 address", line);

		// [::1]:; or [::1];
		if (closing_bracket + 1 >= value.size() || value[closing_bracket + 1] != ':')
			throw ConfigException("Missing port after IPv6 address", line);
	
		result.host = value.substr(1, closing_bracket - 1);
		portString = value.substr(closing_bracket + 2);
	}
	else
	{
		size_t colon = value.find(':');

		// no colon
		if (colon == std::string::npos)
		{
			//listen 8080;
			result.host = "";
			portString = value;
		}
		else
		{
			// listen localhost:8080
			if (colon == 0)
				throw ConfigException("Missing host in listen directive", line);
			result.host = value.substr(0, colon);
			portString = value.substr(colon + 1);
		}
		
	}

	if(portString.empty())
		throw ConfigException("Missing port", line);

	result.port = parsePort(portString, line);
	return result;
}

int Parser::parsePort(std::string& portString, int line)
{
	//check if all num
	for (size_t i = 0; i < portString.size(); ++i)
	{
		if (portString[i] > '9' || portString[i] < '0')
			throw ConfigException("Invalid Port Number: can only contain positive digits", line);
	}

		//Check Range
	int port = stoi(portString);
	if (port < 1 || port > 65535)
		throw ConfigException("Invalid Port Number: must be between 1 and 65535", line);
	return (port);
}


	// void Parser::parseListenDirective(ServerConfig& server)
	// {
	// 	if (atEnd())
	// 		throw ConfigException("Missing token after listen", currentLine());

	// 	const Token& token = currentToken(); 
	// 	if(token._type != WORD)
	// 		throw ConfigException("Missing token after listen", "Port Number", token._line);

	// 	server.port = parsePort(token);
	// 	std::cout << "parseListenDirective(): " << server.port << std::endl;
		
	// 	advance();
	// 	expect(";");	
	// }

	void Parser::parseHostDirective(ServerConfig& server)
	{
		std::cout << "parseHostDirective():	" << currentToken()._value << std::endl;

		if(atEnd())
			throw ConfigException("Missing Token after host", currentLine());
		
		const Token& token = currentToken();
		
		if(token._type != WORD)
			throw ConfigException("Missing Token after host", "Host address", currentLine());

		//validate address with inet_pton()
		struct	in_addr address;
		int		result = inet_pton(AF_INET, token._value.c_str(), &address);

		if(result == 0)
			throw ConfigException("Invalid IPv4 address", token._line);

		if(result == -1)
			throw ConfigException("inet_pton failed", token._line);
		std::cout << result << std::endl;

		server.host = token._value;

		advance();
		expect(";");
	}


	void Parser::parseServerNameDirective(ServerConfig& server)
	{
		std::cout << "parseServerNameDirective():	" << currentToken()._value << std::endl;
		(void)server;
		advance();
		expect(";");
	}

	void Parser::parseRootDirective(ServerConfig& server)
	{
		std::cout << "parseRootDirective():	" << currentToken()._value << std::endl;
		(void)server;
		advance();
		expect(";");
	}

	void Parser::parseIndexDirective(ServerConfig& server)
	{
		std::cout << "parseIndexDirective():	" << currentToken()._value << std::endl;
		(void)server;
		advance();
		expect(";");
	}

	void Parser::parseMaxBodySizeDirective(ServerConfig& server)
	{
		std::cout << "parseMaxBodySizeDirective():	" << currentToken()._value << std::endl;
		(void)server;
		advance();
		expect(";");
	}

	void Parser::parseErrorPageDirective(ServerConfig& server)
	{
		std::cout << "parseErrorPageDirective():	" << currentToken()._value << std::endl;
		(void)server;
		advance();
		expect(";");
	}



LocationConfig Parser::parseLocation()
{
	expect("location");
	expect("{");

	LocationConfig location;

	while(!atEnd() && currentToken()._value != "}")
	{
		std::cout << currentToken()._value << std::endl;
		advance();
	}

	expect("}");
	return location;
}


 //consumes tokens with advance() - just for testing atEnd() and advance()
void Parser::printTokens()
{
	expect("server");
	expect("{");


	while(!atEnd())
	{
		const Token& token = _tokens[_current];
		std::cout << "-------------------------------" << std::endl;
		std::cout << "Token:	" << _current << std::endl;
		std::cout << "Value:	" << token._type << std::endl;
		std::cout << "Type:	" << token.print_type() << std::endl;
		std::cout << "Line:	" << token._line << std::endl;
		advance();
	}
}
//Print Config structure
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