#include "Parser.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <regex> //for checking the validity of regex patterns


// 
// LOCATION
// 
ParsedLocation Parser::parseLocation()
{
	expect("location");
	Token token = consumeWordToken();
	ParsedLocation location;
	location.declaration_line = token._line;

	validateRegexURI(token, location.config);
	if (location.config.path.empty())
		location.config.path = validateURI(token);
	std::cout << "LOCATION PARSING RESULT" << location.config.path << std::endl;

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
		else if (token._value == "return")
		{
			if (loc_state.return_)
				throw ConfigException("Duplicate redirect directive", token._line);
			location.return_dir = parseReturnDirective();
			loc_state.return_ = true;		
		}
		else if (token._value == "cgi")
		{
			if (loc_state.cgi)
				throw ConfigException("Duplicate cgi directive", token._line);
			location.cgi = parseCGIDirective();
			loc_state.cgi = true;
		}
		else if (token._value == "upload")
		{
			if (loc_state.upload)
				throw ConfigException("Duplicate upload directive", token._line);
			location.upload = parseUploadDirective();
			loc_state.upload = true;
		}
		else if (token._value == "index")
		{
			if (loc_state.index)
				throw ConfigException("Duplicate index directive", token._line);
			location.index = parseIndexDirective();
			loc_state.index = true;
			std::cout << "\nINDEX SETTING"  << std::endl;
			std::cout << "parseIndexDirective() location.index: " << location.index << std::endl;
		}	
		else if (token._value == "client_max_body_size")
		{
			if (loc_state.client_max_body_size)
				throw ConfigException("Duplicate client_max_body_size directive");
			location.client_max_body_size = parseMaxBodySizeDirective();
			loc_state.client_max_body_size = true;
		}
		else if (token._value == "error_page")
			parseErrorPageDirective(location.error_pages);
		else
			throw ConfigException("uknown location directive", token._line);
	}

}

void Parser::validateRegexURI(const Token& token, LocationConfig& location) {
	std::string possible_path;
	if (token._value == "~") {
		location.is_regex = true;
		Token new_token = consumeWordToken();
		possible_path = new_token._value;
		if (possible_path.empty())
			throw ConfigException("Empty regex pattern", new_token._line);
		try {
			std::regex patern(possible_path);
		}
		catch(const std::regex_error& e) {
			throw ConfigException("Invalid regex pattern", new_token._line);
		}	
		location.path = possible_path;
	}
}

std::string Parser::validateURI(const Token& token)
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
// REDIRECT
//
ReturnConfig Parser::parseReturnDirective()
{	
	ReturnConfig return_dir;
	Token code_token = consumeWordToken();
	std::optional<Token> text_token; //wraps a potentially empty version of a struct
	if (currentToken()._type == WORD)
		text_token = consumeWordToken();
	expect(";");

	return_dir.code = parseReturnCode(code_token);
	if (std::find(allowed_redirect_codes.begin(), allowed_redirect_codes.end(), 
			return_dir.code) != allowed_redirect_codes.end()) {
		return_dir.is_redirect = true;
		if (text_token)
			return_dir.new_path = validateRedirectPath(*text_token);
		else
			throw ConfigException("No redirect path: " + code_token._value, code_token._line);
	}
	else if (text_token) 
		return_dir.message = text_token->_value;
	//maybe should validate the message as well?? I dont think its a big deal?
	return_dir.enabled = true;
	return return_dir;
}

int Parser::parseReturnCode(const Token& code_token)
{
	size_t parsed;

	try {
		parsed = strToSizeT(code_token._value);
	}
	catch(const std::exception&)
	{
		throw ConfigException("Invalid return code: " + code_token._value, code_token._line);
	}
	
	// overflow safety check before size_t to int conversion
	if (parsed > static_cast<size_t>(std::numeric_limits<int>::max()))
		throw ConfigException("Invalid return code: " + code_token._value, code_token._line);

	int code = static_cast<int>(parsed);
	if (parsed < 100 || parsed > 599)
		throw ConfigException("Invalid status code range", "100-599", code_token._line);

	return code;
}

std::string Parser::validateRedirectPath(const Token& token)
{
	const std::string& target = token._value;

	if(target.empty())
		throw ConfigException("Empty redirect path", token._line);

	if (target.find("\r") != std::string::npos ||
		target.find("\n") != std::string::npos)
		throw ConfigException("Invalid redirect path", token._line);

	if (target[0] == '/')
		return target;

	size_t scheme_len;

	if (target.compare(0, 7, "http://") == 0)
		scheme_len = 7;
	else if (target.compare(0, 8, "https://") == 0)
		scheme_len = 8;
	else
		throw ConfigException("Invalid redirect path", token._line);
	
	if(target.size() == scheme_len)
		throw ConfigException("Missing redirect host", token._line);
	
	if(target[scheme_len] == '/' || target[scheme_len] == '#' || target[scheme_len] == '?')
		throw ConfigException("Invalid redirect path", token._line);
	
	return target;
}

// 
// CGI
// 

bool Parser::parseCGIDirective()
{
	Token flag = consumeWordToken();
	expect(";");

	if (flag._value == "on")
		return true;
	if (flag._value == "off")
		return false;
	throw ConfigException("Invalid CGI: allows 'on' / 'off'", flag._line);
}

bool Parser::parseUploadDirective() {
	Token flag = consumeWordToken();
	expect(";");

	if (flag._value == "on")
		return true;
	if (flag._value == "off")
		return false;
	throw ConfigException("Invalid upload directive: allows 'on' / 'off'", flag._line);
}


bool Parser::lookslikeIPv4(const std::string& host)
{
	if (host.empty())
		return false;

	for (size_t i = 0; i < host.size(); i++)
	{
		if((host[i] < '0' || host[i] > '9') && host[i] != '.')
			return false;
	}
	return true;
}

bool Parser::isValidIPv6(const std::string& host)
{
	if (host.empty())
		return false;

	struct in6_addr addr;

	return (inet_pton(AF_INET6, host.c_str(), &addr) == 1);
}

bool Parser::isValidIPv4(const std::string& host)
{
	if (host.empty())
		return false;

	struct in_addr addr;

	return (inet_pton(AF_INET, host.c_str(), &addr) == 1);
}
