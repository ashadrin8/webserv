/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:59:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/06/23 15:07:46 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.hpp"

std::string getReason(int status) {
	switch (status) {
		case 200: return "OK";
		case 201: return "Created";
		case 204: return "No Content";
		case 400: return "Bad Request";
		case 403: return "Forbidden";
		case 404: return "Not Found";
		case 405: return "Method Not Allowed";
		case 500: return "Internal Server Error";
		default: return "Unknown";
	}
}

std::string trim_spaces(const std::string& line) {
	std::string trimmed;
	size_t start = 0;
	size_t end = line.size();
	while (start < end && 
			(line[start] == ' ' || line[start] == '\t'))
		start++;
	while (end > start && 
			(line[end - 1] == ' ' || line[end - 1] == '\t'))
		end--;
	trimmed = line.substr(start, end - start);
	return trimmed;
}