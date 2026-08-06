/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.hpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 15:00:27 by ashadrin          #+#    #+#             */
/*   Updated: 2026/08/06 12:10:38 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>

//fwd declared
struct conf;
struct Config;

std::string getReason(int status);
std::string trim_spaces(const std::string& line);


void fake_config_A_to_B(Config &config_A, Config& config_B);
void fake_config_B(Config &config);



