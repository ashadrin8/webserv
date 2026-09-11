/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:53:28 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/08 20:09:40 by ashadrin         ###   ########.fr       */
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

		void parse(const std::string& request);

		void test();
		void print();
		void clear();

	private:
		void parseRequestLine(std::string& request_line);
		void process_headline(std::string& line);
		void parseHeaders(std::string& line);
		void parseBody(std::string& body);
};
