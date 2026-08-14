/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:59:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/08/14 22:57:22 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.hpp"
#include "Config.hpp" //B
// #include "ServerConfig.hpp" //A

std::string getReason(int status) {
	switch (status) {
		case 200: return "OK";
		case 201: return "Created";
		case 204: return "No Content";
		case 400: return "Bad Request";
		case 403: return "Forbidden";
		case 404: return "Not Found";
		case 405: return "Method Not Allowed";
		case 500: return "Internal Server Error";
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


//B
// void fake_config_B(Config &config)
// {
// 	ServerConfig fake_server;
	
// 	fake_server.port = 8080;
// 	fake_server.host = "0.0.0.0";
// 	fake_server.server_name = "candy.com";
// 	config.servers.push_back(fake_server);

// 	ServerConfig fake_server_2;
	
// 	fake_server_2.port = 8080;
// 	fake_server_2.host = "::";
// 	fake_server_2.server_name = "candy.com";
// 	config.servers.push_back(fake_server_2);

// 	ServerConfig fake_server_3;
	
// 	fake_server_3.port = 8080;
// 	fake_server_3.host = "::";
// 	fake_server_3.server_name = "cake.com";
// 	config.servers.push_back(fake_server_3);

// 	ServerConfig fake_server_4;
	
// 	fake_server_4.port = 8080;
// 	fake_server_4.host = "0.0.0.0";
// 	fake_server_4.server_name = "cake.com";
// 	config.servers.push_back(fake_server_4);
// }
// void fake_config_B(Config &config)
// {
// 	ServerConfig fake_server;
	
// 	fake_server.port = 8080;
// 	fake_server.host = "127.0.0.1";
// 	fake_server.server_name = "localhost";
// 	fake_server.root = "./www";
// 	fake_server.index = "index.html";
// 	fake_server.client_max_body_size = 1000000;
// 	fake_server.error_pages[404] = "./errors/404.html";

// 	LocationConfig fake_loc;
// 	fake_loc.path = "/";
// 	fake_loc.methods.push_back("GET");
// 	fake_loc.methods.push_back("POST");
// 	fake_loc.methods.push_back("DELETE");
// 	fake_loc.autoindex = false;
	
// 	fake_server.locations.push_back(fake_loc);
// 	config.servers.push_back(fake_server);

// 	ServerConfig fake_server_2;
	
// 	fake_server_2.port = 6969;
// 	fake_server_2.host = "127.0.0.69";
// 	fake_server_2.server_name = "get_nuddles";
// 	fake_server_2.root = "./www";
// 	fake_server_2.index = "index.html";
// 	fake_server_2.client_max_body_size = 1000000;
// 	fake_server_2.error_pages[404] = "./errors/404.html";
// 	fake_server_2.error_pages[69] = "./errors/69.html";

// 	LocationConfig fake_loc_2;
// 	fake_loc_2.path = "/";
// 	fake_loc_2.methods.push_back("GET");
// 	fake_loc_2.autoindex = false;
	
// 	fake_server_2.locations.push_back(fake_loc_2);

// 	config.servers.push_back(fake_server_2);
// }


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