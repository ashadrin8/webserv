/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestHandling.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:06:02 by ashadrin          #+#    #+#             */
/*   Updated: 2026/08/28 17:29:46 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
# include "Response.hpp"
# include <fstream>
# include <cstdio> //for remove()
# include <unistd.h> //for access()
# include "Routing.hpp"

Response handleRequest(Request& req, const Config& config);
void handleGet(Response& response, const std::string& path);