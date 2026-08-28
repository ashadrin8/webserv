/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:27:00 by ashadrin          #+#    #+#             */
/*   Updated: 2026/07/12 16:55:39 by ashadrin         ###   ########.fr       */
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
	UNKNOWN
};


struct Route {
	//reference would mean that it can't be default or reassigned, so pointer
	ServerConfig* config;
	LocationConfig* location_config;
	std::string filesystemPath;
	RouteType type = UNKNOWN;
	bool hasIndex = false;
	bool autoindexOn = false;
	bool methodAllowed = false;
	int errorCode = 0;
};

std::vector<ServerConfig>::iterator findHost(Config& config, Request& request);
std::vector<LocationConfig>::iterator findLocation(ServerConfig* server, Request& request);
void checkingMethods(Request& request, Route& route);