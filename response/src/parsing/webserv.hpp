/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   webserv.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 11:46:47 by mrazem            #+#    #+#             */
/*   Updated: 2026/06/23 11:46:48 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef WEBSERV_HPP
#define WEBSERV_HPP

#include <vector>
#include <map>
#include <iostream>

enum Config_error
{
	CONFIG_OK = 0,
	CONFIG_ERR_MISSING_ARGUMENT,
	CONFIG_ERR_OPEN_FAILED,
	CONFIG_ERR_READ_FAILED,
	CONFIG_ERR_PARSE_FAILED,
	CONFIG_ERR_INVALID_PORT,
	CONFIG_ERR_UKNOWN
};

struct Location_config
{
	std::string path;
	std::vector<std::string> methods;
	bool autoindex;
};

struct Server_config
{
	int listen;
	std::string host;
	std::string server_name;

	std::string root;
	std::string index;

	size_t client_max_body_size;
	std::map<int, std::string> error_pages;
	std::vector<Location_config> locations;
};

struct Config
{
	std::vector<Server_config> servers;
};

#endif