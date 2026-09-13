/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:27:00 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/13 15:48:58 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

# include "Config.hpp"
# include "Request.hpp"
# include <sys/stat.h> //for stat struct and its statuses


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
};

// Route processRoute(const Config& config, Request& request);
Route processRoute(const std::vector<const ServerConfig*>& possible_configs, Request& request);
const ServerConfig* findHost(const Config& config, Request& request);
const LocationConfig* findLocation(const ServerConfig* server, Request& request);
void checkingMethods(Request& request, Route& route);
void decidingType (Route& route);
void decidingNoLocationType(Route& route);

const ServerConfig* selectServerConfig( const Request& req, const std::vector<const ServerConfig*>& client_socket_configs);



//DEBUGERY
void printRoute(Route& route);
