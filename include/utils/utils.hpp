/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:00:27 by ashadrin          #+#    #+#             */
/*   Updated: 2026/08/14 22:32:36 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>
#include <netdb.h>
#include <limits>

//fwd declared
struct Config;

std::string getReason(int status);
std::string trim_spaces(const std::string& line);

int get_address_data(const addrinfo& candidate, std::string& address, int& port);
size_t strToSizeT(const std::string& str);

void fake_config_B(Config &config);






