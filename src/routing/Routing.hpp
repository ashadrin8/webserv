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

enum RouteType {
	STATIC_FILE,
	CGI,
	REDIRECT,
	DIRECTORY_LISTING,
	UNKNOWN
};


struct Route {
	//reference would mean that it can't be default or reassigned, so pointer
	Config* serverConfig;
	std::string filesystemPath;
	RouteType routeType = UNKNOWN;
	bool hasIndex = false;
	bool autoindexOn = false;
	bool methodAllowed = false;
};