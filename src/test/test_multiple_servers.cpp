/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.cpp                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 11:46:20 by mrazem            #+#    #+#             */
/*   Updated: 2026/07/05 11:21:19 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Config.hpp"
#include <iostream>
#include <fstream>
#include "Socket.hpp"
#include "ListeningSocket.hpp"
#include "EventLoop.hpp"

ConfigError parse_config(std::ifstream &file, Config& config)
{
	(void)config;
	(void) file;

	// TODO
	// parse and return CONFIG_ERR_PARSE_FAILED on failure
	// parse listen
	// Config_error err;
	// parse port
	// parse server_name

	// parse root
	// parse index
	// parse max_body_size
	// parse error_page
	// parse location/locations


	return CONFIG_OK;
}

std::string config_error_message(enum ConfigError error, const std::string &path)
{
	switch(error)
	{
		case CONFIG_ERR_MISSING_ARGUMENT:
			return "Usage: ./webserv <path_to_config>";
		case CONFIG_ERR_OPEN_FAILED:
			return "Error: could not open config: " + path;
		case CONFIG_ERR_READ_FAILED:
			return "Error: failed reading config: " + path;
		case CONFIG_ERR_PARSE_FAILED:
			return "Error: failed parsing config: " + path;
		case CONFIG_ERR_INVALID_PORT:
			return "Error: invalid port in config: " + path;
		default:
			return "Error: uknown config error";
	}
}


ConfigError import_config(char *config_path, Config& config)
{
	std::ifstream file(config_path);
	if(!file)
		return CONFIG_ERR_OPEN_FAILED;

	ConfigError err = parse_config(file, config);

	if (err != CONFIG_OK)
		return err;

	// std::cout << file.rdbuf() << std::endl;
	return CONFIG_OK;
}

void fake_config(Config &config)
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

void print_error_pages(std::map<int, std::string>& err_pages)
{
	std::cout << "Err_pages:" << std::endl;
	std::cout << "Code	" << "Path" << std::endl;
	for(auto it = err_pages.begin(); it != err_pages.end(); it++)
	{
		std::cout << it->first << "	" << it->second << std::endl;
	}
}

void print_methods(std::vector<std::string>& methods)
{
	std::cout << "Methods:	";
	for(auto it = methods.begin(); it != methods.end(); it++)
	{
		std::cout << *it;
		if (std::next(it) != methods.end())
			std::cout << " ";
	}
	std::cout << std::endl;
}
void print_locations(std::vector<LocationConfig>& loc)
{
	std::cout << "Locations:" << std::endl;
	for (auto it = loc.begin(); it != loc.end(); it++)
	{
		std::cout << "Path:	" << it->path << std::endl;
		print_methods(it->methods);
		std::cout << "Autoindex:	" << it->autoindex << std::endl;
	}
}

void print_server_config(ServerConfig& sc)
{
	std::cout << "Server name:	" << sc.server_name << std::endl; 
	std::cout << "Host:Port	" << sc.host << ":" << sc.listen << std::endl;
	std::cout << "Root:		" << sc.root << std::endl;
	std::cout << "Index:		" << sc.index << std::endl;
	std::cout << "maxbody_size:	" << sc.client_max_body_size << std::endl;
	print_error_pages(sc.error_pages);
	print_locations(sc.locations);
}

void print_config(Config &c)
{
	std::cout << "/////////////////////////// servers ///////////////////" << std::endl;
	for (auto it = c.servers.begin(); it != c.servers.end(); it++)
	{
		print_server_config(*it);
		if (std::next(it) != c.servers.end())
		{
			std::cout << std::endl;
		}
	}
	std::cout << "DONE" << std::endl;
}

int main(int ac, char **av)
{
	if (ac != 2)
	{
		std::cerr << config_error_message(CONFIG_ERR_MISSING_ARGUMENT, "") << std::endl;
		return 1;
	}
	
	
// TODO: PARSE THE CONFIG
	Config config;
	ConfigError err = import_config(av[1], config);
	if (err != CONFIG_OK)
	{
		std::cerr << config_error_message(err, av[1]) << std::endl;
		return 1;
	}
	fake_config(config);

	try
	{
		EventLoop main_loop(config);
		ListeningSocket* srv_1 = new ListeningSocket(config.servers[0]);
		ListeningSocket* srv_2 = new ListeningSocket(config.servers[1]);
		main_loop.add_socket(srv_1, POLLIN);
		main_loop.add_socket(srv_2, POLLIN);
		main_loop.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	
	// print_server_config(a);
	// print_config(config);
	// Socket* bdc = new ServerSocket(&a);
	// Socket* client = new ClientSocket(123);
	// ServerSocket asd(&a);
	// std::cout << "asd fd:	" << asd.getFd() << std::endl;
	
	// std::cout << "bdc fd:	" << bdc->getFd() << std::endl;

	// std::cout << file.rdbuf() << std::endl;
	// // std::cout << file << std::endl;

	return 0;
}