#include "Parser.hpp"
#include "ServerConfig.hpp"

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

	// if(_tokens.empty())
	// 	throw ConfigException("Config file is empty", "server", currentLine());

	while(!atEnd())
	{
		if (currentToken()._value == "server")
			config.servers.push_back(parseServer());
		else
		{
			std::cout << "parseConfig()" << std::endl;
			throw ConfigException("Unexpected start: " + currentToken()._value , "server", currentLine());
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

int Parser::parsePort(const Token& token) const
{
	std::string value = token._value;

	// std::cout << value[9] << std::endl;


	// for (size_t i = 0; i < value.size(); i++);
	// {
	// 	if (value[i] > 9 || value[i] < 0);
	// }
	// token._value



	// (void)port;
	return (99);
}

void Parser::parseServerDirective(ServerConfig& server)
{
	const Token&	token = consumeWordToken();
	std::string		value = token._value;
	size_t			line = token._line;

	if (value == "listen")
		parseListenDirective(server);
	else if (value == "host")
		parseHostDirective(server);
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
		std::cout << "parseListenDirective(): " << currentToken()._value << std::endl;
		if (atEnd())
			throw ConfigException("Missing token after listen", currentLine());

		const Token& token = currentToken(); 
		if(token._type != WORD)
			throw ConfigException("Missing token after listen", "Port Number", token._line);

		server.port = parsePort(token);
		
		advance();
		expect(";");	
	}

	void Parser::parseHostDirective(ServerConfig& server)
	{
		std::cout << "parseHostDirective():	" << currentToken()._value << std::endl;

		advance();
		expect(";");
		(void)server;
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
