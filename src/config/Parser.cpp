#include "Parser.hpp"
#include "Config.hpp"
#include <arpa/inet.h>
#include <sys/stat.h>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <limits>
#include <algorithm>


Parser::Parser(std::istream& input)
:_tokens(tokenize(input)), _current(0)
{
};

std::vector<Token> Parser::tokenize(std::istream& input)
{
	std::string line;
	std::vector<Token> tokens;
	std::size_t line_num = 0;

	while (std::getline(input, line))
	{
		++line_num;
		std::string processed;

		for (std::size_t i = 0; i < line.size(); i++)
		{
			char c = line[i];
			
			//if comment skip line
			if (c == '#' && (i == 0 || std::isspace(line[i - 1])))
				break;

			//if this add spaces
			if (c == '{' || c == '}' || c == ';')
			{
				processed += ' ';
				processed += c;
				processed += ' ';
			}
			else
				processed += c;
			//printitout	
		}
		//do something with processed
		std::stringstream ss(processed);//splits on whitespace
		std::string word;

		//TODO: REFACTOR INTO PICK TYPE
		while (ss >> word)
		{
			TokenType type = WORD;
			if (word == "{")
				type = OPEN_BRACE;
			else if(word == "}")
				type = CLOSED_BRACE;
			else if (word == ";")
				type = SEMICOLON;
				
			tokens.push_back(Token(type, word, line_num));
			// std::cout << word << std::endl;
		}
	}
	return tokens;
}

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
		throw ConfigException("expected '" + expected + "', but its missing", currentLine());

	if (currentToken()._value != expected)
		throw ConfigException("expected '" + expected + "', got '" + currentToken()._value + "'", currentLine());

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
			throw ConfigException("Unexpected token at top level: \"" + currentToken()._value + "\"", 
			"server or EOF", currentLine());
		}
	}

	if (config.servers.empty())
		throw ConfigException("Config must contain a server block", "server", 1);
	return config;
}




// 
// PRINT UTILS
// 
void Parser::printServerDirective(ServerConfig& server)
{
	std::cout << "Port:			" << server.port << std::endl;
	std::cout << "Host:			" << server.host << std::endl;
	std::cout << "Srv_name:		" << server.server_names[0] << std::endl;
	std::cout << "root:			" << server.root << std::endl;
	std::cout << "index:			" << server.index << std::endl;
	std::cout << "client_max_body_size:	" << server.client_max_body_size << std::endl;
	std::cout << "autoindex:		" << server.autoindex << std::endl;
	std::cout << "error_pages.size():	" << server.error_pages.size() << std::endl;
	std::cout << "locations.size():	" << server.locations.size() << std::endl;
}


// //Print Config structure
// void printConfig(Config& config) {
// 	for (size_t i = 0; i < config.servers.size(); i++)
// 	{
// 		const ServerConfig& server = config.servers[i];

// 		std::cout << "========== SERVER " << i + 1 << " ==========" << std::endl;
// 		std::cout << "listen: " << server.port << std::endl;
// 		std::cout << "host: " << server.host << std::endl;
// 		printServerNames(server.server_names);
// 		// std::cout << "server_name: ";
// 		for(size_t i = 0; i < server.server_names.size(); i++)
// 		{
// 			std::cout << server.server_names[i];
// 			if (i + 1 < server.server_names.size())
// 				std::cout << ", ";
// 		}
// 		std::cout << std::endl;
// 		std::cout << "root: " << server.root << std::endl;
// 		std::cout << "index: " << server.index << std::endl;
// 		std::cout << "client_max_body_size: " << server.client_max_body_size << std::endl;

// 		std::cout << "locations:" << std::endl;

// 		for (size_t j = 0; j < server.locations.size(); j++)
// 		{
// 			const LocationConfig& location = server.locations[j];

// 			std::cout << "  ---------- location " << j + 1 << " ----------" << std::endl;
// 			std::cout << "  path: " << location.path << std::endl;
// 			std::cout << "  root: " << location.root << std::endl;

// 			std::cout << "  methods: ";
// 			for (size_t k = 0; k < location.methods.size(); k++)
// 			{
// 				std::cout << location.methods[k];
// 				if (k + 1 < location.methods.size())
// 					std::cout << ", ";
// 			}
// 			std::cout << std::endl;
			
// 			if(location.return_dir.enabled)
// 			{
// 				std::cout << "return_dir: ";
// 				std::cout << location.return_dir.code << " new_path: " << location.return_dir.new_path << std::endl;  
// 			}
			
// 			std::cout << "  autoindex: ";
// 			if (location.autoindex)
// 				std::cout << "on";
// 			else
// 				std::cout << "off";
// 			std::cout << std::endl;

// 			std::cout << "  cgi: ";
// 			if (location.cgi)
// 				std::cout << "on";
// 			else
// 				std::cout << "off";
// 			std::cout << std::endl;
// 		}

// 		std::cout << std::endl;
// 	}
// }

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
