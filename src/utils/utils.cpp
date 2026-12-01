/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:59:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/12/01 12:29:23 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.hpp"
#include "Config.hpp" //B

std::string getReason(int status) {
	switch (status) {
		case 100: return "Continue";
		case 101: return "Switching Protocols";
		case 102: return "Processing";
		case 200: return "OK";
		case 201: return "Created";
		case 204: return "No Content";
		case 301: return "Moved Permanently";
		case 302: return "Found";
		case 303: return "See Other";
		case 400: return "Bad Request";
		case 401: return "Unauthorized";
		case 403: return "Forbidden";
		case 404: return "Not Found";
		case 405: return "Method Not Allowed";
		case 408: return "Request Timeout";
		case 411: return "Length Required";
		case 413: return "Payload Too Large";
		case 415: return "Unsupported Media Type";
		case 421: return "Misdirected Request";
		case 429: return "Too Many Requests";
		case 500: return "Internal Server Error";
		case 501: return "Not Implemented";
		case 502: return "Bad Gateway";
		case 503: return "Service Unavailable";
		case 504: return "Gateway Timeout";
		default: return "Unknown";
	}
}

std::string trim_spaces(const std::string& line) {
	std::string trimmed;
	size_t start = 0;
	size_t end = line.size();
	while (start < end && 
			(line[start] == ' ' || line[start] == '\t'))
		start++;
	while (end > start && 
			(line[end - 1] == ' ' || line[end - 1] == '\t'))
		end--;
	trimmed = line.substr(start, end - start);
	return trimmed;
}

int get_address_data(const addrinfo& candidate, std::string& address, int& port)
{
	char host[NI_MAXHOST];
	char service[NI_MAXSERV];

	int status = getnameinfo(candidate.ai_addr, candidate.ai_addrlen, 
		host, sizeof(host),
		service, sizeof(service),
		NI_NUMERICHOST | NI_NUMERICSERV);

	if (status != 0)
		return -1;

	address = host;
	port = std::atoi(service);
	
	return 0;
}

size_t strToSizeT(const std::string& str)
{
	if (str.empty())
		throw std::invalid_argument("strToSizeT: string empty");
	for (size_t i = 0; i < str.size(); i++)
	{
		if (str[i] > '9' || str[i] < '0')
			throw std::invalid_argument("strToSizeT: non numeric character in: " + str);
	}
	
	size_t num = 0;
	size_t max = std::numeric_limits<size_t>::max();
	
	for(size_t i = 0; i < str.size(); i++)
	{
		size_t digit = str[i] - '0';
		if(num > (max - digit) / 10)
			throw std::overflow_error("Number too large - overflow");
		num = num * 10 + digit;
	}
	return num;
}


std::string toLower(const std::string& str)
{
	std::string result = str;

	for (size_t i = 0; i < result.size(); i++ )
	{
		result[i] = std::towlower(static_cast<unsigned char>(result[i]));
	}
	return result;
}

// 
// PRINTING
// 
void printServerNames(const std::vector<std::string>& server_names)
{
	std::cout << "server_names: " ;
	for (size_t i = 0; i < server_names.size(); i++)
	{
		std::cout << server_names[i] << " ";
	}
	std::cout << std::endl;
}

void printMethods(const std::vector<std::string>& methods)
{
	std::cout << "methods: " ;
	for (size_t i = 0; i < methods.size(); i++)
	{
		std::cout << methods[i] << " ";
	}

	std::cout << std::endl;
}


//Print Config structure
void printConfig(Config& config) {
	for (size_t i = 0; i < config.servers.size(); i++)
	{
		const ServerConfig& server = config.servers[i];

		std::cout << "========== SERVER " << i + 1 << " ==========" << std::endl;
		std::cout << "listen: " << server.port << std::endl;
		std::cout << "host: " << server.host << std::endl;
		printServerNames(server.server_names);
		std::cout << "root: " << server.root << std::endl;
		std::cout << "index: " << server.index << std::endl;
		printAutoindex(server.autoindex);
		std::cout << "client_max_body_size: " << server.client_max_body_size << std::endl;
		if (server.return_dir.enabled)
			printReturnConfig(server.return_dir);
		printMethods(server.methods);
		printCGI(server.autoindex);
		printCgiInterpreters(server.cgi_interpreters);
		printErrorPages(server.error_pages);
		printLocations(server.locations);
		std::cout << std::endl;
	}
}

void printCgiInterpreters(const std::map<std::string, std::string>& interpreters) {
	std::cout << "cgi interpreters:" << std::endl;
	
	for (auto it = interpreters.begin(); it != interpreters.end(); it++) {
		std::cout << it->first << ": " << it->second << std::endl;
	}
	
}

void printLocations(const std::vector<LocationConfig>& locations)
{
	std::cout << "locations:" << std::endl;

		for (size_t j = 0; j < locations.size(); j++)
		{
			const LocationConfig& location = locations[j];

			std::cout << "  #" << j + 1 << " --- location " << location.path << " ----------" << std::endl;
			std::cout << "  path: " << location.path << std::endl;
			std::cout << "  root: " << location.root << std::endl;
			std::cout << "  index: " << location.index << std::endl;
			std::cout << "  ";
			printAutoindex(location.autoindex);
			std::cout << "  client_max_body_size: " << location.client_max_body_size << std::endl;
			if(location.return_dir.enabled)
			{
				std::cout << "  ";
				printReturnConfig(location.return_dir);
			}
			std::cout << "  ";
			printMethods(location.methods);
			std::cout << "  ";
			printCGI(location.cgi);
			std::cout << "  ";
			printErrorPages(location.error_pages);
			std::cout << std::endl;
		}
}

void printCGI(const bool& cgi)
{
		std::cout << "cgi: ";
		if (cgi)
			std::cout << "on";
		else
			std::cout << "off";
		std::cout << std::endl;
}
void printAutoindex(const bool& autoindex)
{
		std::cout << "autoindex: ";
		if (autoindex)
			std::cout << "on";
		else
			std::cout << "off";
		std::cout << std::endl;
}
void printReturnConfig(const ReturnConfig& ret)
{
	std::cout << "return: ";
	if (ret.code)
		std::cout << ret.code << " ";
	if (!ret.message.empty())
		std::cout << ret.message << " ";
	if (!ret.new_path.empty())
		std::cout << ret.new_path << " ";
	std::cout << std::endl;
	std::cout << "  enabled: " << ret.enabled << std::endl;
	std::cout << "  is_redirect: " << ret.is_redirect << std::endl;

}


void printErrorPages(const std::map<int, std::string>& error_pages)
{
	std::cout << "Error_pages: " << std::endl;
	for (auto it = error_pages.begin(); it != error_pages.end(); it++ )
	{
		std::cout << "  " << it->first << " " << it->second << std::endl;
	}
}