#include "Parser.hpp"
#include "Config.hpp"
#include <arpa/inet.h>
#include <sys/stat.h>
#include <cerrno>
#include <cstring>
#include <unistd.h>
#include <limits>
#include <algorithm>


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

ServerConfig Parser::parseServer()
{
	expect("server");
	expect("{");

	ServerConfig			server;
	ServerDirectiveState	state;

	std::vector<ParsedLocation> parsed_locations;

	while(!atEnd() && currentToken()._value != "}")
	{
		if (currentToken()._value == "location")
		{
			ParsedLocation location = parseLocation();
			if (isDuplicateLocation(parsed_locations, location))
				throw ConfigException("Duplicate location detected: " + location.config.path, location.declaration_line);
			parsed_locations.push_back(location);
		}
		else
			parseServerDirective(server, state);
	}
	expect("}");

	resolveLocationState(server, parsed_locations);
	return server;
}

bool Parser::isDuplicateLocation(const std::vector<ParsedLocation>& parsed_locations, const ParsedLocation& location)
{
	for (size_t i = 0; i < parsed_locations.size(); i++)
	{
		if(location.config.path == parsed_locations[i].config.path)
			return true;
	}
	return false;
}


void Parser::resolveLocationState(ServerConfig& server, const std::vector<ParsedLocation>& parsed_locations)
{
	for (size_t i = 0; i < parsed_locations.size(); i++)
	{

		LocationConfig			resolved = parsed_locations[i].config;
		LocationDirectiveState	state = parsed_locations[i].loc_state;

		if (!state.autoindex)
			resolved.autoindex = server.autoindex;

		//set default methods
		if (!state.methods)
			{
				resolved.methods.push_back("GET");
				resolved.methods.push_back("POST");
				resolved.methods.push_back("DELETE");
			}

		if (!state.root)
			resolved.root = server.root;
		
		//add to serverConfig
		server.locations.push_back(resolved);
	}
}


void Parser::parseServerDirective(ServerConfig& server, ServerDirectiveState& state)
{
	Token			token = consumeWordToken();
	std::string		value = token._value;
	size_t			line = token._line;

	if (value == "listen")
	{
		if (state.listen)
			throw ConfigException("Duplicate listen directive", line);
		parseListenDirective(server);
		state.listen = true;
	}
	else if (value == "server_name")
	{
		if (state.server_name)
			throw ConfigException("Duplicate server_name directive", line);
		parseServerNameDirective(server);
		state.server_name = true;
	}
	else if (value == "root")
	{
		if (state.root)
			throw ConfigException("Duplicate root directive", line);
		server.root = parseRootDirective();
		state.root = true;
	}
	else if (value == "index")
	{
		if(state.index)
			throw ConfigException("Duplicate index directive", line);
		parseIndexDirective(server);
		state.index = true;
	}
	else if (value == "client_max_body_size")
	{
		if (state.client_max_body_size)
			throw ConfigException("Duplicate client_max_body_size", line);
		parseMaxBodySizeDirective(server);
		state.client_max_body_size = true;
	}
	else if (value == "autoindex")
	{
		if(state.autoindex)
			throw ConfigException("Duplicate autoindex directive", line);	
		server.autoindex = parseAutoindexDirective();
		state.autoindex = true;
	}
	else if (value == "error_page")
		parseErrorPageDirective(server);
	else
		throw ConfigException("Uknown server directive", value, line);
	}


// 
// LISTEN
//
void Parser::parseListenDirective(ServerConfig& server)
{
	const Token& token = consumeWordToken();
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
	
	// IPv6 branch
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

	// Ipv4 or only port branch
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

	//localhost:;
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

// 
// SERVER_NAME
// 
bool Parser::hasServerName(const ServerConfig& server, const std::string& name)const
{
	for (size_t i = 0; i < server.server_names.size(); i++)
	{
		if(server.server_names[i] == name)
			return true;
	}
	return false;
}

void Parser::parseServerNameDirective(ServerConfig& server)
{
	if(atEnd())
		throw ConfigException("Missing server name", "server_name <name>", currentLine());
	
	while (!atEnd() && currentToken()._type != SEMICOLON)
	{
		const Token& token = consumeWordToken();
		if (hasServerName(server, token._value))
		{
			throw ConfigException("Duplicate server_name: " + token._value, token._line);
		}
		server.server_names.push_back(token._value);
	}
	expect(";");
}


// 
// ROOT
// 
std::string Parser::parseRootDirective()
{
	if (atEnd())
		throw ConfigException("Missing Root path", ".www/...", currentLine());

	Token token = consumeWordToken();
	expect(";");
	
	validateRoot(token._value, token._line);
	return token._value;
}

void Parser::validateRoot(const std::string& path, size_t line) const
{
	struct stat info;
	
	//valid path?
	if (stat(path.c_str(), &info) < 0)
	{
		int err = errno;
		throw ConfigException(std::string("Invalid root: '") + path + "': " + strerror(err), line);
	}

	//is directory?
	if (!S_ISDIR(info.st_mode))
		throw ConfigException(std::string("Configured root: '") + path + "' is not a directory", line);

	// correct permisions?
	// X_OK for execution and traversing, R_OK potentially? for just reading?
	// TODO: validate R_OK for when autoindex is on; validation after config is built?
	if(access(path.c_str(), X_OK) < 0)
	{
		int err = errno;
		throw ConfigException(std::string("Invalid root: ") + strerror(err), line);
	}
}

// 
// INDEX
// 
void Parser::parseIndexDirective(ServerConfig& server)
{
	if (atEnd())
		throw ConfigException("Missing index file name", currentLine());

	Token token = consumeWordToken();
	expect(";");
	server.index = token._value;
}


// 
// MAX_BODY_SIZE
// 
void Parser::parseMaxBodySizeDirective(ServerConfig& server)
{
	if(atEnd())
		throw ConfigException("Missing max body size amount", currentLine());

	Token token = consumeWordToken();
	expect(";");
	server.client_max_body_size = parseNum(token._value, token._line);
}

size_t Parser::parseNum(const std::string& value, size_t line)
{
	if (value.empty())
		throw ConfigException("Max_body_size: Number empty", line);

	size_t multiplier;
	std::string numPart;
	char last_char = value[value.size() - 1];
	size_t result;

	switch (last_char)
	{
		case 'k':
		case 'K':
			numPart = value.substr(0, value.size() - 1);
			multiplier = 1024;
			break;
		case 'm':
		case 'M':
			numPart = value.substr(0, value.size() - 1);
			multiplier = 1024 * 1024; 
			break;
	
		default:
			numPart = value;
			multiplier = 1;
		break;
	}

	//safe convert from str to size_t
	size_t num;
	try
	{
		num = strToSizeT(numPart);
	}
	catch(const std::invalid_argument&)
	{
		throw ConfigException("client_max_body_size: invalid numeric value", line);
	}
	catch(const std::overflow_error&)
	{
		throw ConfigException("client_max_body_size: Overflow - number too large", line);
	}


	// check if safe to multiply with multiplier
	size_t max = std::numeric_limits<size_t>::max();
	if (num > (max / multiplier))
		throw ConfigException("client_max_body_size: Overflow - number too large", line);

	result = num * multiplier;
	return result;
}

// 
// AUTOINDEX 
// 
bool Parser::parseAutoindexDirective()
{
	if(atEnd())
		throw ConfigException("Missing autoindex option:", currentLine());
	Token token = consumeWordToken();
	expect(";");
	if (token._value == "on")
		return true;
	if (token._value == "off")
		return false;
	throw ConfigException("Autoindex: invalid option: '" + token._value + "'", token._line);
}


// 
// ERROR_PAGE
// 
void Parser::parseErrorPageDirective(ServerConfig& server)
{
	if(atEnd())
		throw ConfigException("Incomplete error_page directive", currentLine());
	
	std::vector<Token> err_code_tokens;
	while(!atEnd() && currentToken()._type == WORD)
	{
		Token curr = consumeWordToken();
		err_code_tokens.push_back(curr);
	}

	// needs at least a code and URI - so vec.back() is safe;
	if (err_code_tokens.size() < 2)
		throw ConfigException("Need at least one status code + URI", currentLine());

	//validate path and codes
	std::string path = validateURI(err_code_tokens.back());
	std::vector<int> codes = parseErrorPageCodes(err_code_tokens);
	expect(";");

	//populate the error_pages map
	validateErrorPageDuplicates(server, codes, err_code_tokens);
	for (size_t i = 0; i < codes.size(); i++)
	{	
		int code = codes[i];
		server.error_pages[code] = path;
	}
}

void Parser::validateErrorPageDuplicates(const ServerConfig& server, const std::vector<int>& codes, const std::vector<Token>& err_code_tokens) const
{
	for (size_t i = 0; i < codes.size(); i++)
	{
		int code = codes[i];
		if(server.error_pages.find(code) != server.error_pages.end() || (std::find(codes.begin(), codes.begin() + i, code) != codes.begin() + i))
		{
			const Token& token = err_code_tokens[i];
			throw ConfigException("Duplicate error status code: " + token._value, token._line);
		}
	}
}

std::vector<int> Parser::parseErrorPageCodes(const std::vector<Token>& err_code_tokens) const
{
	std::vector<int> valid_codes;
	for(size_t i = 0; i < err_code_tokens.size() - 1; i++)
	{
		size_t parsed;
		const Token& token = err_code_tokens[i];
		
		// check if numeric only
		try
		{
			parsed = strToSizeT(token._value);
		}
		catch(const std::exception&)
		{
			throw ConfigException("Invalid error status code: " + token._value, token._line);
		}

		// check correct code range
		if (parsed < 300 || parsed > 599)
			throw ConfigException("Invalid error status code range", "300-599", token._line);
	
		int code = static_cast<int>(parsed);		
		valid_codes.push_back(code);
	}
	return valid_codes;
}


// 
// LOCATION
// 
ParsedLocation Parser::parseLocation()
{
	expect("location");
	Token token = consumeWordToken();
	ParsedLocation location;
	location.declaration_line = token._line;
	location.config.path = validateURI(token);

	expect("{");
	parseLocationDirective(location.config, location.loc_state );
	expect("}");

	return location;
}

void Parser::parseLocationDirective(LocationConfig& location, LocationDirectiveState& loc_state)
{
	while (!atEnd() && currentToken()._value != "}")
	{
		Token token = consumeWordToken();
		if (token._value == "root")
		{
			if (loc_state.root)
				throw ConfigException("Duplicate root directive", token._line);
			location.root = parseRootDirective();
			loc_state.root = true;
		}
		else if (token._value == "methods")
		{
			if (loc_state.methods)
				throw ConfigException("Duplicate methods directive", token._line);
			location.methods = parseMethodsDirective();
			loc_state.methods = true;
		}
		else if (token._value == "autoindex")
		{
			if (loc_state.autoindex)
				throw ConfigException("Duplicate autoindex directive", token._line);
			location.autoindex = parseAutoindexDirective();
			loc_state.autoindex = true;
		}
		// else if (token._value == "cgi")
		// {
		// 	if (state.cgi)
		// 		throw ConfigException("Duplicate cgi directive", token._line);
		// 	parseCGIDirective();
		// 	state.cgi = true;
		// }
			else
				throw ConfigException("uknown location directive", token._line);
	}

}

std::string Parser::validateURI(const Token& token) const
{
	std::string path = token._value;
	if (path.empty())
		throw ConfigException("Empty URI path", token._line);
	else if(path[0] != '/')
		throw ConfigException("Invalid URI path", "/...", token._line);
	return path;
}

// 
// METHODS
// 
std::vector<std::string> Parser::parseMethodsDirective()
{
	if(atEnd())
		throw ConfigException("Incomplete methods directive", currentLine());
	
	std::vector<Token> method_tokens;
	while(!atEnd() && currentToken()._type == WORD)
	{
		Token curr = consumeWordToken();
		method_tokens.push_back(curr);
	}

	if (method_tokens.empty())
		throw ConfigException("Need at least one method", currentLine());
	
	expect(";");
	std::vector<std::string> methods = parseMethods(method_tokens);
	return methods;
}


std::vector<std::string> Parser::parseMethods(const std::vector<Token>& method_tokens)
{
	std::vector<std::string> valid_methods;

	for (size_t i = 0; i < method_tokens.size(); i++)
	{
		std::string method = method_tokens[i]._value;

		if (!isValidMethod(method))
			throw ConfigException("Invalid method: '" + method_tokens[i]._value + "'" , method_tokens[i]._line);
		if (isDuplicateMethod(valid_methods, method))
			throw ConfigException("Duplicate method: '" + method_tokens[i]._value + "'", method_tokens[i]._line);
		valid_methods.push_back(method);
	}

	return valid_methods;

}

bool Parser::isDuplicateMethod(const std::vector<std::string>& valid_methods, const std::string& method)
{
	for (size_t i = 0; i < valid_methods.size(); i++)
	{
		if (method == valid_methods[i])
			return true;
	}

	return false;
}

bool Parser::isValidMethod(const std::string& method)
{
	if (method == "GET" || method == "POST" || method == "DELETE")
		return true;
	return false;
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


//Print Config structure
void printConfig(Config& config) {
	for (size_t i = 0; i < config.servers.size(); i++)
	{
		const ServerConfig& server = config.servers[i];

		std::cout << "========== SERVER " << i + 1 << " ==========" << std::endl;
		std::cout << "listen: " << server.port << std::endl;
		std::cout << "host: " << server.host << std::endl;
		std::cout << "server_name: ";
		for(size_t i = 0; i < server.server_names.size(); i++)
		{
			std::cout << server.server_names[i];
			if (i + 1 < server.server_names.size())
				std::cout << ", ";
		}
		std::cout << std::endl;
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

// void printMethods()
// {
// 	Config _con


// }