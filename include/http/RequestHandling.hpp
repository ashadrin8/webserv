/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestHandling.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:06:02 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/06 19:47:19 by ashadrin         ###   ########.fr       */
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

Response handleRequest(Request& request,  const std::vector<const ServerConfig*>& client_socket_configs);
void handleGet(Response& response, const std::string& path);
void handlePost(Response& response, Route& route, Request& request);
std::string choose_extension(Request& request);
void handleDelete(Response& response, const std::string& path);