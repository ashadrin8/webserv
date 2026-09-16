/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:53:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/16 08:17:29 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <algorithm>
#include "utils.hpp"

//class is better because you can't accidentally use enum as integer
//no intermixing or colliding with other identifiers
enum Method {
	GET,
	POST,
	DELETE,
	UNKNOWN
};

class Request {
	public:
		Method method = UNKNOWN;
		std::string path;
		std::string version;

		std::map<std::string, std::string> headers;
		
		//can be text, json, binary music, etc. - not necessarily comes in one piece
		std::string body;

		void parse(const std::string& request);

		void test();
		void print();
		void clear();

	private:

		//hostname + port = host
		std::string _hostname;
		int			_socket_port;
		bool 		_port_set = false;
	
		void parseRequestLine(std::string& request_line);
		void process_headline(std::string& line);
		void parse_HeaderLine(std::string& line);

//
// HEADERS PARSING
//
		void parseHeaders(std::string& line);
		void validateHeaders(std::string& header_name, std::string& value);
		
		void parseHeadersHost(std::string value);
		std::string extractHostName(const std::string& host);
		int parsePort(const std::string& portString);

		void parseBody(std::string& body);

};
