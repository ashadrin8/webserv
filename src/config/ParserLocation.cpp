#include "Parser.hpp"
#include <algorithm>
#include <arpa/inet.h>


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
		else if (token._value == "redirect")
		{
			if (loc_state.redirect)
				throw ConfigException("Duplicate redirect directive", token._line);
			location.redirect = parseRedirectDirective();
			loc_state.redirect = true;		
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
// REDIRECT
//
RedirectConfig Parser::parseRedirectDirective()
{
	
	RedirectConfig redirect;
	Token code_token = consumeWordToken();
	Token path_token = consumeWordToken();
	expect(";");

	redirect.code = parseRedirectCode(code_token);
	redirect.new_path = parseRedirectPath(path_token);
	// redirect.new_path = validateURI(path_token);
	redirect.enabled = true;
	return redirect;
}

int Parser::parseRedirectCode(const Token& code_token)
{
	size_t parsed;

	try {
		parsed = strToSizeT(code_token._value);
	}
	catch(const std::exception&)
	{
		throw ConfigException("Invalid redirect code: " + code_token._value, code_token._line);
	}
	
	// overflow safety check before size_t to int conversion
	if (parsed > static_cast<size_t>(std::numeric_limits<int>::max()))
		throw ConfigException("Invalid redirect code: " + code_token._value, code_token._line);

	int code = static_cast<int>(parsed);
	
	if (std::find(allowed_redirect_codes.begin(), allowed_redirect_codes.end(), code) == allowed_redirect_codes.end())
		throw ConfigException("Unsupported redirect code: " + code_token._value, code_token._line);

	return code;
}
// EXTERNAL REDIRECT
// http://              scheme
// https://             scheme
// www.whatever.com     host
// :8080                optional port
// /some/path           optional path
// ?id=5                optional query
// #section             optional fragment
std::string Parser::parseRedirectPath(const Token& path_token)
{
	std::string target = path_token._value;
	
	if (target.empty())
		throw ConfigException("Invalid redirect path", path_token._line);

	if (target[0] == '/')
	{
		target = validateURI(path_token);
		std::cout << "Internal Branch: " << target << std::endl;
	}

	else if (target.compare(0,7, "http://") == 0)
	{
		// external http
		std::string host = target.substr(7);
		if (host.empty() || host[0] == '/')
			throw ConfigException("Invalid host", path_token._line);
		std::cout << "External URL: " << host << std::endl;
		if (host[0] == '[')
		{
			size_t closing_bracket = host.find(']');
			if (closing_bracket == std::string::npos)
				throw ConfigException("Invalid IPv6");
			std::string real_host = host.substr(1, closing_bracket - 1);
			if (real_host.empty())
				throw ConfigException("Empty IPv6 redirect host", path_token._line);

			struct in6_addr addr;
			if (inet_pton(AF_INET6, real_host.c_str(), &addr) != 1)
				throw ConfigException("Invalid IPv6 redirect host", path_token._line);


			if (host[closing_bracket + 1] == ':')
			{
				size_t port_start = closing_bracket + 2;
				size_t port_end = host.find_first_of("/#?", port_start);
				std::cout << "PORT_START: " << port_start << std::endl;
				std::cout << "PORT_END: " << port_end << std::endl;
				std::string port = host.substr(port_start, port_end - port_start);
				std::cout << "PORT: " << port << std::endl;
			}
			else if(host[closing_bracket + 1 == '/'] || host[closing_bracket + 1 == '#'] || host[closing_bracket + 1 == '?'])
			{
				std::string rest = host.substr(closing_bracket + 2);
				std::cout << "REST: " << rest << std::endl;
			}

			else
				throw ConfigException("Malformed URL after host", path_token._line);

			std::cout << "REALHOST: " << real_host << std::endl;
			std::cout << "IPv6" << std::endl;
			
		}
		
	}

	else if (target.compare(0,8, "https://") == 0)
	{
		//external https
		std::cout << "External URL: https " << std::endl;
	}
	else
		throw ConfigException("Invalid redirect target", path_token._line);

	return target;
}