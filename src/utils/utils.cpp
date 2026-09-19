/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:59:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/14 23:04:29 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "utils.hpp"
#include "Config.hpp" //B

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

int get_address_data(const addrinfo& candidate, std::string& address, int& port)
{
	char host[NI_MAXHOST];
	char service[NI_MAXSERV];

	int status = getnameinfo(candidate.ai_addr, candidate.ai_addrlen, 
		host, sizeof(host),
		service, sizeof(service),
		NI_NUMERICHOST | NI_NUMERICSERV);

	if (status != 0)
		return -1;

	address = host;
	port = std::atoi(service);
	
	return 0;
}

size_t strToSizeT(const std::string& str)
{
	if (str.empty())
		throw std::invalid_argument("strToSizeT: string empty");
	for (size_t i = 0; i < str.size(); i++)
	{
		if (str[i] > '9' || str[i] < '0')
			throw std::invalid_argument("strToSizeT: non numeric character in: " + str);
	}
	
	size_t num = 0;
	size_t max = std::numeric_limits<size_t>::max();
	
	for(size_t i = 0; i < str.size(); i++)
	{
		size_t digit = str[i] - '0';
		if(num > (max - digit) / 10)
			throw std::overflow_error("Number too large - overflow");
		num = num * 10 + digit;
	}
	return num;
}


std::string toLower(const std::string& str)
{
	std::string result = str;

	for (size_t i = 0; i < result.size(); i++ )
	{
		result[i] = std::towlower(static_cast<unsigned char>(result[i]));
	}
	return result;
}
