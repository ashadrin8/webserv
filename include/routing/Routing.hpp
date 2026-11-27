/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:27:00 by ashadrin          #+#    #+#             */
/*   Updated: 2026/11/27 15:06:09 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include "Config.hpp"
# include "Request.hpp"
# include <sys/stat.h> //for stat struct and its statuses
# include <limits.h> //for realpath


enum RouteType {
	UNKNOWN_ROUTE,
	STATIC_FILE,
	CGI, //common gateway interface
	RETURN_,
	DIRECTORY_LISTING,
	UPLOAD
};


struct Route {
	//reference would mean that it can't be default or reassigned, so pointer
	const ServerConfig* config;
	const LocationConfig* location_config;
	const LocationConfig* regex_location;
	const ReturnConfig* return_config;

	std::string filesystemPath;
	RouteType type = UNKNOWN_ROUTE;
	
	bool hasIndex = false;
	bool autoindexOn = false;
	
	bool methodAllowed = false;
	int errorCode = 0;
	bool no_file_yet = false;
	std::string filename;
};


const ServerConfig* selectServerConfig( const Request& req, 
		const std::vector<const ServerConfig*>& client_socket_configs, Route& route);
Route processRoute(const std::vector<const ServerConfig*>& possible_configs, Request& request);
const ServerConfig* findHost(const Config& config, Request& request);
const LocationConfig* findLocation(const ServerConfig* server, Request& request);
const LocationConfig* findRegexLocation(const ServerConfig* server, Request& request);

bool valid_path(std::string& path, Route& route, Request& request);

bool listsMethod(const LocationConfig* location, const std::string method);
void checkingMethods(Request& request, Route& route);

void decidingType (Route& route, Request& request);
void decidingNoLocationType(Route& route);

bool extension_is_registered(Route& route);

void print_route(const Route& route);