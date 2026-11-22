/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:53:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/11/22 12:39:38 by ashadrin         ###   ########.fr       */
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
		std::string query_string;
		std::string version;

		std::map<std::string, std::string> headers;
		
		//can be text, json, binary music, etc. - not necessarily comes in one piece
		std::string body;
		std::string full_string;
		size_t headers_end;

		void parse_head(const std::string& request);
		void parseBody();

		std::string methodToString(Method M);

		void parse(const std::string& request);//for testing
		void test();
		void print();
		void clear();
		
		//hostname + port = host
		std::string hostname;
		int			host_port;
		bool 		port_set = false;
		bool		chunked = false;
		
	private:
	
		void parseRequestLine(std::string& request_line);
		void process_headline(std::string& line);
		void parse_HeaderLine(std::string& line);

//
// HEADERS PARSING
//
		void parseHeaders(std::string& line);
		void validateAndStoreHeaders(std::string& header_name, std::string& value);
		
		void parseHeadersHost(std::string& value);
		int parsePort(const std::string& portString);

		void length_check();

};
