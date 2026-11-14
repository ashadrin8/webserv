/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestHandling.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:06:02 by ashadrin          #+#    #+#             */
/*   Updated: 2026/11/13 20:24:32 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
# include "Response.hpp"
# include <fstream>
# include <cstdio> //for remove()
# include <unistd.h> //for access()
# include "Routing.hpp"
# include "Cgi.hpp"
# include <stdlib.h>
# include <string>
# include <iostream> //for writing a post requst body into a file
# include <ctime> //for naming a file with a time() timestamp
# include "WebServer.hpp"

Response handleRequest(Request& request, Response& response, Route& route,
	const std::vector<const ServerConfig*>& client_socket_configs);
void handleGet(Response& response, const std::string& path);
void handlePost(Response& response, Route& route, Request& request);
std::string choose_extension(Request& request);
void handleDelete(Response& response, const std::string& path);
void processReturn(Response& response, Route& route);
void processListing(Route& route, Response& response);