/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:59:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/07/05 14:00:29 by mrazem           ###   ########.fr       */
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

// //A
// //Takes A populates B struct with A data
// void fake_config_A_to_B(conf &config_A, Config& config_B)
// {
// 	ServerConfig fake_server;
	
// 	// Currently parsed
// 	fake_server.listen = config_A.port;
// 	fake_server.host = config_A.host;
// 	fake_server.root = config_A.root;
// 	fake_server.index = config_A.index;

// 	fake_server.client_max_body_size = 1000000;
// 	fake_server.error_pages[404] = "./errors/404.html";

// 	LocationConfig fake_loc;
// 	fake_loc.path = "/";
// 	fake_loc.methods.push_back("GET");
// 	fake_loc.methods.push_back("POST");
// 	fake_loc.methods.push_back("DELETE");
// 	fake_loc.autoindex = false;

// 	fake_server.locations.push_back(fake_loc);
// 	config_B.servers.push_back(fake_server);
// }

//B
void fake_config_B(Config &config)
{
	ServerConfig fake_server;
	
	fake_server.listen = 8080;
	fake_server.host = "127.0.0.1";
	fake_server.server_name = "localhost";
	fake_server.root = "./www";
	fake_server.index = "index.html";
	fake_server.client_max_body_size = 1000000;
	fake_server.error_pages[404] = "./errors/404.html";

	LocationConfig fake_loc;
	fake_loc.path = "/";
	fake_loc.methods.push_back("GET");
	fake_loc.methods.push_back("POST");
	fake_loc.methods.push_back("DELETE");
	fake_loc.autoindex = false;
	
	fake_server.locations.push_back(fake_loc);
	config.servers.push_back(fake_server);

	ServerConfig fake_server_2;
	
	fake_server_2.listen = 6969;
	fake_server_2.host = "127.0.0.69";
	fake_server_2.server_name = "get_nuddles";
	fake_server_2.root = "./www";
	fake_server_2.index = "index.html";
	fake_server_2.client_max_body_size = 1000000;
	fake_server_2.error_pages[404] = "./errors/404.html";
	fake_server_2.error_pages[69] = "./errors/69.html";

	LocationConfig fake_loc_2;
	fake_loc_2.path = "/";
	fake_loc_2.methods.push_back("GET");
	fake_loc_2.autoindex = false;
	
	fake_server_2.locations.push_back(fake_loc_2);

	config.servers.push_back(fake_server_2);
}