/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:27:00 by ashadrin          #+#    #+#             */
/*   Updated: 2026/08/28 16:10:44 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include "ServerConfig.hpp"
# include "Request.hpp"
# include <sys/stat.h> //for stat struct and its statuses
# include <limits.h> //for realpath


enum RouteType {
	STATIC_FILE,
	CGI, //common gateway interface
	REDIRECT,
	DIRECTORY_LISTING,
	UNKNOWN_ROUTE
};


struct Route {
	//reference would mean that it can't be default or reassigned, so pointer
	const ServerConfig* config;
	const LocationConfig* location_config;
	std::string filesystemPath;
	RouteType type = UNKNOWN_ROUTE;
	bool hasIndex = false;
	bool autoindexOn = false;
	bool methodAllowed = false;
	int errorCode = 0;
	bool no_file_yet = false;
	std::string filename;
};

Route processRoute(const std::vector<const ServerConfig*>& possible_configs, Request& request);

const ServerConfig* selectServerConfig( const Request& req, const std::vector<const ServerConfig*>& client_socket_configs);
// const ServerConfig* findHost(const Config& config, Request& request);
const LocationConfig* findLocation(const ServerConfig* server, Request& request);

bool valid_path(std::string& path, Route& route, Request& request);
void checkingMethods(Request& request, Route& route);
void decidingType (Route& route);
void decidingNoLocationType(Route& route);

void print_route(const Route& route);