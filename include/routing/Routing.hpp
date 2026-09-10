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

Route processRoute(const Config& config, Request& request);
const ServerConfig* findHost(const Config& config, Request& request);
const LocationConfig* findLocation(const ServerConfig* server, Request& request);
void checkingMethods(Request& request, Route& route);
void decidingType (Route& route);
void decidingNoLocationType(Route& route);

//DEBUG
void printServerConfig(const ServerConfig* s_config);
void printRoute(Route& route);
