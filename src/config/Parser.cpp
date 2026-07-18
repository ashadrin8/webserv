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
		throw ConfigException("unexpected end of config", currentToken()._line);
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

std::string Parser::consumeWord()
{
	if (atEnd())
		throw ConfigException("unexpected end of configuration", currentToken()._line);
	if (currentToken()._type != WORD)
	{
		std::string message;
		message = "expected a value, got: '" + currentToken()._value + "'";
		throw ConfigException(message, currentToken()._line);
	}
	
	std::string word = currentToken()._value;
	advance();
	return word;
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
			parseDirective(server);

		// std::cout << currentToken()._value << std::endl;
		// advance();
	}

	expect("}");
	return server;
}


void Parser::printDirective(ServerConfig& server)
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

int Parser::parsePort(std::string port)
{
	(void)port;
	return (999);
}

void Parser::parseDirective(ServerConfig& server)
{
	expect("listen");
	std::string value = consumeWord();
	expect(";");
	server.port = parsePort(value);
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