/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:53:21 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/19 12:07:12 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Request.hpp"
#include "HttpException.hpp"

//\r - carriage return
//headers, even if single line, must have a separate /r/n at the end
///n/n is not idiomatic but sometimes gets acceptd
void Request::parse(const std::string& request) {

	size_t first_end = request.find("\r\n");
	if (first_end == std::string::npos)
		throw BadRequest();
	std::string request_line = request.substr(0, first_end);
	parseRequestLine(request_line);

	size_t headers_end = request.find("\r\n\r\n");
	if (headers_end == std::string::npos)
		throw BadRequest();
	std::string headers = request.substr(first_end + 2, headers_end - (first_end + 2));
	parseHeaders(headers);

	std::string body = request.substr(headers_end + 4);
	parseBody(body);
}
	
// GET /index.html HTTP/1.1 ----- method, path, version
// stringstream - processing strings as streams
//istringstream(read-only), ostringstream(write-only), stringstream(classic two-way)
void Request::parseRequestLine(std::string& request_line) {
	std::istringstream stream(request_line);
	std::string method_part;

	if (!(stream >> method_part >> path >> version))
		throw BadRequest();

	size_t query = path.find("?");
	if (query != std::string::npos) {
		query_string = path.substr(query + 1);
		std::string proper_path = path.substr(0, query);
		path = proper_path;
	}
	if (method_part == "GET")
		method = GET;
	else if (method_part == "POST")
		method = POST;
	else if (method_part == "DELETE")
		method = DELETE;
	else
		method = UNKNOWN;
}

void Request::process_headline(std::string& line) {
	if (line.empty())
		return;

	size_t colon = line.find(":");
	if (colon == std::string::npos)
		return ;

	//http header field names are usually case-insensitive ("host", "Host", "HOST")
	//to_lower should be called on unsigned char
	for (size_t i = 0; i < colon; i++) 
		line[i] = std::tolower(line[i]);
	std::string name = trim_spaces(line.substr(0, colon));
	std::string value = trim_spaces(line.substr(colon + 1));
	headers[name] = value;
}

// Host: localhost
// Content-Type: text/plain
// Content-Length: 11
void Request::parseHeaders(std::string& line) {
	std::string cur_line;
	size_t pos_start = 0;
	size_t pos_end = 0;
	while (pos_end != line.size()) {
		pos_end = line.find("\r\n", pos_start);
		if (pos_end == std::string::npos)
			pos_end = line.size();
		cur_line = line.substr(pos_start, pos_end - pos_start);
		process_headline(cur_line);
		if (pos_end == line.size())
			break;
		pos_start = pos_end + 2;
	}
}


//if Transfer-Encoding: chunked, then client is trying to send data as it encounters it - in small portions.
//size, newline, chunk. usually also a concluding zero-size chunk:
// 7\r\n
// oh Mio,
// 8\r\n
//  my Mio!\r\n
// 0\r\n
// \r\n
void Request::parseBody(std::string& line) {
	if (headers["transfer-encoding"] == "chunked") {
		size_t chunk_size = 0;
		std::string number;
		size_t separator;
		std::string to_add;
		for (size_t i = 0; i < line.size();) {
			separator = line.find("\r\n", i);
			number = line.substr(i, separator - i);
			chunk_size = std::stoi(number, NULL, 16); //16 to switch it from hexadecimal
			//HTTP chunked design shows numbers in hexadecimal to make it more compact
			if (chunk_size == 0)
				break;
			to_add = line.substr(separator + 2, chunk_size);
			body += to_add;
			i = separator + 2 + chunk_size + 2;
		}
	}
	else
		body = line;
}

void Request::print() {
	std::cout << "\nmethod: ";
	switch (method) {
		case GET:
			std::cout << "GET\n";
			break;
		case POST:
			std::cout << "POST\n";
			break;
		case DELETE:
			std::cout << "DELETE\n";
			break;
		case UNKNOWN:
			std::cout << "UNKNOWN\n";
			break;
	}
	std::cout	<< "path: " << path << "\n"
			<< "version: " << version << std::endl;
			std::cout << "headers:\n";
	// range-based for
	for (const auto &kv : headers) {
		std::cout << "  " << kv.first << ": " << kv.second << "\n";
	}
	std::cout << "body size: " << body.size() 
	<< "\nbody: " << body << std::endl;

}

void Request::clear() {
	method = UNKNOWN;
	path.clear();
	version.clear();
	headers.clear();
	body.clear();
}

void Request::test() {
	std::string simpleGet = "GET /index.html HTTP/1.1\r\n"
						"Host: localhost\r\n"
						"Connection: close\r\n"
						"\r\n";
	parse(simpleGet);
	print();
	clear();

	std::string simplePost = "POST /submit HTTP/1.1\r\n"
							"Host: localhost\r\n"
							"Content-Type: text/plain\r\n"
							"Content-Length: 11\r\n"
							"\r\n"
							"blorbozard\n";
	parse(simplePost);
	print();
	clear();

	std::string simpleDelete = "DELETE /music.mp3 HTTP/1.1\r\n"
							"Host: localhost\r\n"
							"\r\n";
	parse(simpleDelete);
	print();
	clear();

	std::string spaces = "GET / HTTP/1.1\r\n"
					"Host    :    localhost\r\n"
					"Content-Length     :      5\r\n"
					"\r\n"
					"hello";
	parse(spaces);
	print();
	clear();

	std::string no_colon = "GET / HTTP/1.1\r\n"
						"Host localhost\r\n"
						"Connection: close\r\n";
	try {
		parse(no_colon);
		print();
		clear();
	}
	catch (const std::exception &e) {
		std::cout << e.what() << std::endl;
	}

	std::string completely_lost = "GETONLY\r\n";
	try {
		parse(completely_lost);
		print();
		clear();
	}
	catch (const std::exception &e) {
		std::cout << e.what() << std::endl;
	}
}
