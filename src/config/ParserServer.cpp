#include "Parser.hpp"
#include <unistd.h>
#include <cerrno>
#include <cstring>
#include <sys/stat.h>
#include <limits>
#include <algorithm>

ServerConfig Parser::parseServer()
{
	size_t						server_line = currentLine();

	expect("server");
	expect("{");

	ServerConfig				server;
	ServerDirectiveState		state;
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
	validateServerConfig(server, server_line);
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

		LocationConfig					resolved = parsed_locations[i].config;
		const LocationDirectiveState&	state = parsed_locations[i].loc_state;

		if (!state.index)
			resolved.index = server.index;
		if (!state.autoindex)
			resolved.autoindex = server.autoindex;
		if (!state.methods)
			resolved.methods = server.methods;
		if (!state.root)
			resolved.root = server.root;
		if (!state.cgi)
			resolved.cgi = server.cgi;
		if (!state.client_max_body_size)
			resolved.client_max_body_size = server.client_max_body_size;

		mergeErrorPages(server.error_pages, resolved.error_pages);
		validateRoot(resolved.root, resolved.autoindex, parsed_locations[i].declaration_line);

		//add to serverConfig
		server.locations.push_back(resolved);
	}
}
//merge server and location error_pages, server pages get overwritten by location rules;
void Parser::mergeErrorPages(const std::map<int, std::string>& srv_error_pages, 
													std::map<int, std::string>& loc_error_pages)
{
	for (auto it = srv_error_pages.begin(); it != srv_error_pages.end(); it++)
	{
		if (loc_error_pages.find(it->first) == loc_error_pages.end())
			loc_error_pages[it->first] = it->second;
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
		server.index = parseIndexDirective();
		std::cout << "\nINDEX SETTING"  << std::endl;
		std::cout << "parseServerDirective() server.index: " << server.index << std::endl;
		state.index = true;
	}
	else if (value == "client_max_body_size")
	{
		if (state.client_max_body_size)
			throw ConfigException("Duplicate client_max_body_size", line);
		server.client_max_body_size = parseMaxBodySizeDirective();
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
		parseErrorPageDirective(server.error_pages);
	else if (value == "return") {
		if (state.return_)
			throw ConfigException("Duplicate return directive", line);
		server.return_dir = parseReturnDirective();
		state.return_ = true;
	}
	else if (value == "methods")
	{
		if(state.methods)
			throw ConfigException("Duplicate methods directive", line);
		server.methods = parseMethodsDirective();
		state.methods = true;
	}
	else if (value == "cgi")
	{
		if(state.cgi)
			throw ConfigException("Duplicate cgi directive", line);
		server.cgi = parseCGIDirective();
		state.cgi = true;
	}
	else if (value == "cgi_interpreter") {
		parseCgiInterpreter(server);
	}
	else
		throw ConfigException("Uknown server directive", value, line);
	}

void Parser::parseCgiInterpreter(ServerConfig& server) {
	if (atEnd())
		throw ConfigException("Empty cgi interpreter line", currentLine());
	Token extension = consumeWordToken();
	Token executable = consumeWordToken();
	expect(";");
	server.cgi_interpreters[extension._value] = executable._value;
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
	
		result.host = toLower(value.substr(1, closing_bracket - 1));
		if(!isValidIPv6(result.host))
			throw ConfigException("Invalid IPv6 address", line);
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
			result.host = toLower(value.substr(0, colon));
			portString = value.substr(colon + 1);
		}
		if(lookslikeIPv4(result.host) && !isValidIPv4(result.host))
			throw ConfigException("Invalid IPv4 address", line);
	}

	result.port = parsePort(portString, line);
	return result;
}

int Parser::parsePort(const std::string& portString, int line)
{
	if (portString.empty())
		throw ConfigException("Missing port", line);
	
	//check if all num
	for (size_t i = 0; i < portString.size(); ++i)
	{
		if (portString[i] > '9' || portString[i] < '0')
			throw ConfigException("Invalid Port Number: can only contain positive digits", line);
	}


	//Check Range
	size_t port;
	try
	{
		port = strToSizeT(portString);
	}
	catch(const std::exception& )
	{
		throw ConfigException("Invalid port number", line);
	}

	if (port < 1 || port > 65535)
		throw ConfigException("Invalid Port Number: must be between 1 and 65535", line);
	return (static_cast<int>(port));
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
		std::string server_name = toLower(token._value);
		if (hasServerName(server, server_name))
		{
			throw ConfigException("Duplicate server_name: " + token._value, token._line);
		}
		server.server_names.push_back(server_name);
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
	return token._value;
}

// ROOT VALIDATION
// checks if path is a valid path and if the directory has correct execute permissions;
// if autoindex is 'on' it checks for reading permissions for listing
void Parser::validateRoot(const std::string& path, bool autoindex, size_t line) const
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

	if(access(path.c_str(), X_OK) < 0)
	{
		int err = errno;
		throw ConfigException(std::string("Invalid root: ") + strerror(err), line);
	}

	//autoindex needs read access
	if (autoindex && access(path.c_str(), R_OK) < 0)
	{
		int err = errno;
		throw ConfigException(std::string("Root cannot be listed: ") + strerror(err), line);
	}
}

// 
// INDEX
// 
std::string Parser::parseIndexDirective()
{
	if (atEnd())
		throw ConfigException("Missing index file name", currentLine());

	Token token = consumeWordToken();
	expect(";");

	if(token._value[0] == '/')
		throw ConfigException("Index must be a relative filename - '/' too much?", token._line);
	return token._value;
}

// 
// MAX_BODY_SIZE
// 
size_t Parser::parseMaxBodySizeDirective()
{
	if(atEnd())
		throw ConfigException("Missing max body size amount", currentLine());

	Token token = consumeWordToken();
	expect(";");
	return parseNum(token._value, token._line);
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
void Parser::parseErrorPageDirective(std::map<int, std::string>& error_pages)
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
	validateErrorPageDuplicates(error_pages, codes, err_code_tokens);
	for (size_t i = 0; i < codes.size(); i++)
	{	
		int code = codes[i];
		error_pages[code] = path;
	}
}

void Parser::validateErrorPageDuplicates(std::map<int, std::string>& error_pages, const std::vector<int>& codes, const std::vector<Token>& err_code_tokens) const
{
	for (size_t i = 0; i < codes.size(); i++)
	{
		int code = codes[i];
		if(error_pages.find(code) != error_pages.end() || (std::find(codes.begin(), codes.begin() + i, code) != codes.begin() + i))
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


// Validate the server config after resolving inheritance in locations
// checks for impossible combinations?
void Parser::validateServerConfig(const ServerConfig& server, size_t server_line)
{
	validateRoot(server.root, server.autoindex, server_line);
}
