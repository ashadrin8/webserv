/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Request.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:53:21 by ashadrin          #+#    #+#             */
/*   Updated: 2026/11/22 21:21:42 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Request.hpp"
#include "HttpException.hpp"

//\r - carriage return
//headers, even if single line, must have a separate /r/n at the end
///n/n is not idiomatic but sometimes gets acceptd
void Request::parse_head(const std::string& request) {
	// std::cout << "Request::parse()" << std::endl;
	std::cout << "entered parsing" << std::endl;
	
	size_t first_end = request.find("\r\n");
	if (first_end == std::string::npos)
		throw BadRequest();
		
	std::string request_line = request.substr(0, first_end);
	parseRequestLine(request_line);

	headers_end = request.find("\r\n\r\n");
	if (headers_end == std::string::npos) {
		std::cout << "didn't manage to find the headers end" << std::endl;
		throw BadRequest();
	}
	std::string headers = request.substr(first_end + 2, headers_end - (first_end + 2));
	parseHeaders(headers);

	length_check();
}

void Request::length_check() {
	std::cout << "made it to length check" << std::endl;
	if (headers.find("content-length") != headers.end() 
		&& headers.find("transfer-encoding") != headers.end())
		throw BadRequest();
	if (headers.find("content-length") == headers.end() 
		&& headers.find("transfer-encoding") == headers.end())
		headers["content-length"] = "0";
}

// GET /index.html HTTP/1.1 ----- method, path, version
// stringstream - processing strings as streams
//istringstream(read-only), ostringstream(write-only), stringstream(classic two-way)
void Request::parseRequestLine(std::string& request_line) {
	std::cout << "parseRequestLine()" << std::endl;
	
	std::istringstream stream(request_line);
	std::string method_part;
	std::string extra_part;//GET /index.html HTTP/1.1 extrastuffthatmightbehere?

	if (!(stream >> method_part >> path >> version) || stream >> extra_part) {
		std::cout << "didn't manage to split the stream" << std::endl;
		throw BadRequest();
	}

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

std::string Request::methodToString(Method m) {
	switch (m) {
		case GET:    return "GET";
		case POST:   return "POST";
		case DELETE: return "DELETE";
		default:     return "UNKNOWN";
	}
}

// Checks for duplicate entries in the headers map
// can parse the value of the entry for special cases
void Request::validateAndStoreHeaders(std::string& header_name, std::string& value)
{
	std::cout << "Request::validateAndStoreHeaders()" << std::endl;
	if (header_name == "content-length")
	{
		if(headers.find("content-length") != headers.end())
			throw BadRequest();
		if(headers.find("transfer-encoding") != headers.end())
			throw BadRequest(); //cannot be both
	}

	if (header_name == "transfer-encoding")
	{
		if (toLower(value)!= "chunked")
			throw BadRequest();
		if(headers.find("transfer-encoding") != headers.end())
			throw BadRequest();
		if(headers.find("content-length") != headers.end())
			throw BadRequest(); //cannot be both
		chunked = true;
	}
	
	if (header_name == "host")
	{
		if(headers.find("host") != headers.end())
			throw BadRequest();

		parseHeadersHost(value);
	}
	headers[header_name] = value;
}

//Parse the header value, extracts the hostname and port if there is one into the request object
void Request::parseHeadersHost(std::string& value)
{	
	std::cout << "Request::parseHeadersHost()" << std::endl;
	std::cout << "headers['host']: " << value <<std::endl;

	if (value.empty())
		throw BadRequest();
	
	//IPv6 
	if(value[0] == '[')
	{
		size_t closing_bracket = value.find(']');
		if (closing_bracket == std::string::npos)
			throw BadRequest();
		
		hostname = value.substr(1, closing_bracket - 1);
		
		if(closing_bracket + 1 < value.size())
		{
			if (value[closing_bracket + 1] != ':')
				throw BadRequest();
			host_port = parsePort(value.substr(closing_bracket + 2));
			port_set = true;
		}	
	}

	//IPv4
	else
	{
		size_t colon = value.find(':');
		if (colon != std::string::npos)
		{
			hostname = value.substr(0, colon);
			host_port = parsePort(value.substr(colon + 1));
			port_set = true;
		}
		else
			hostname = value;	
	}	
	if (hostname.empty())
		throw BadRequest();
}

void Request::parse_HeaderLine(std::string& line) {
	std::cout << "Request::parse_HeaderLine" << std::endl;
	if (line.empty())
		throw BadRequest();

	size_t colon = line.find(":");
	if (colon == std::string::npos)
		throw BadRequest();

	std::string header_name = toLower((trim_spaces(line.substr(0, colon))));
	std::string value = trim_spaces(line.substr(colon + 1));

	validateAndStoreHeaders(header_name, value);
}

// void Request::process_headline(std::string& line) {
// 	std::cout << "Request::process_headline()" << std::endl;
	
// 	if (line.empty())
// 		return;

// 	size_t colon = line.find(":");
// 	if (colon == std::string::npos)
// 		return ;

// 	//http header field names are usually case-insensitive ("host", "Host", "HOST")
// 	//to_lower should be called on unsigned char
// 	// for (size_t i = 0; i < colon; i++) 
// 	// 	line[i] = std::tolower(line[i]);
// 	std::string name = toLower((trim_spaces(line.substr(0, colon))));
// 	std::string value = trim_spaces(line.substr(colon + 1));

// 	parse_HeaderLine(value);
// 	headers[name] = value;
// }

// Host: localhost
// Content-Type: text/plain
// Content-Length: 11
void Request::parseHeaders(std::string& line) {
	std::cout << "Request::parseHeaders()" << std::endl;
	
	std::string cur_line;
	size_t pos_start = 0;
	size_t pos_end = 0;
	while (pos_end != line.size()) {
		pos_end = line.find("\r\n", pos_start);
		if (pos_end == std::string::npos)
			pos_end = line.size();
		cur_line = line.substr(pos_start, pos_end - pos_start);
		// process_headline(cur_line);
		parse_HeaderLine(cur_line);
		if (pos_end == line.size())
			break;
		pos_start = pos_end + 2;
	}
}

int Request::parsePort(const std::string& portString)
{
	if (portString.empty())
		throw BadRequest();
	
	//check if all num
	for (size_t i = 0; i < portString.size(); ++i)
	{
		if (portString[i] > '9' || portString[i] < '0')
			throw BadRequest();
	}

	//Check Range
	size_t port;
	try
	{
		port = strToSizeT(portString);
	}
	catch(const std::exception& )
	{
		throw BadRequest();
	}

	if (port < 1 || port > 65535)
		throw BadRequest();
	return (static_cast<int>(port));
}



//if Transfer-Encoding: chunked, then client is trying to send data as it encounters it - in small portions.
//size, newline, chunk. usually also a concluding zero-size chunk:
// 7\r\n
// oh Mio,
// 8\r\n
//  my Mio!\r\n
// 0\r\n
// \r\n
void Request::parseBody() {
	std::string body_string = full_string.substr(headers_end + 4);
	// if (headers["transfer-encoding"] == "chunked") {
	// 	size_t chunk_size = 0;
	// 	std::string number;
	// 	size_t separator;
	// 	std::string to_add;
	// 	for (size_t i = 0; i < line.size();) {
	// 		separator = line.find("\r\n", i);
	// 		number = line.substr(i, separator - i);
	// 		chunk_size = std::stoi(number, NULL, 16); //16 to switch it from hexadecimal
	// 		//HTTP chunked design shows numbers in hexadecimal to make it more compact
	// 		if (chunk_size == 0)
	// 			break;
	// 		to_add = line.substr(separator + 2, chunk_size);
	// 		body += to_add;
	// 		i = separator + 2 + chunk_size + 2;
	// 	}
	// }
	// else
		body = body_string;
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

void Request::parse(const std::string& request) {
	// std::cout << "Request::parse()" << std::endl;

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

	body = request.substr(headers_end + 4);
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
