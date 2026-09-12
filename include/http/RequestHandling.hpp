/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestHandling.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:06:02 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/12 01:44:34 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
# include "Response.hpp"
# include <fstream>
# include <cstdio> //for remove()
# include <unistd.h> //for access()
# include "Routing.hpp"
// # include "Cgi.hpp"

// Response handleRequest(Request& req, const Config& config);
Response handleRequest(Request& req, const std::vector<const ServerConfig*>& client_socket_configs);
void handleGet(Response& response, const std::string& path);