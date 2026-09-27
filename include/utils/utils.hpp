/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:00:27 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/27 13:08:08 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>
#include <netdb.h>
#include <limits>
#include <vector>
#include <map>


//fwd declared
struct Config;
struct ReturnConfig;
struct LocationConfig;
struct ServerConfig;

std::string getReason(int status);
std::string trim_spaces(const std::string& line);

int get_address_data(const addrinfo& candidate, std::string& address, int& port);
size_t strToSizeT(const std::string& str);
std::string toLower(const std::string& str);


//PRINTING

void printServerNames(const std::vector<std::string>& server_names);
void printMethods(const std::vector<std::string>& methods);
void printCGI(const bool& cgi);
void printAutoindex(const bool& autoindex);
void printReturnConfig(const ReturnConfig& ret);
void printErrorPages(const std::map<int, std::string>& error_pages);
void printLocations(const std::vector<LocationConfig>& locations);




void fake_config_B(Config &config);






