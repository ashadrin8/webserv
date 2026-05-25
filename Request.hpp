#pragma once

#include <iostream>
#include <map>
#include <string>
#include <sstream>
#include <algorithm>

// GET /index.html HTTP/1.1 ----- method, path, version
// Host: localhost:8080
// User-Agent: Mozilla/5.0
// Accept: text/html ---------headers

// POST /hello HTTP/1.1
// Host: localhost
// Content-Type: text/plain
// Content-Length: 11
//(\r\n)
// blorbozard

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

		void parse(std::string& request);

		void test();
		void print();
		void clear();

	private:
		void parseRequestLine(std::string& request_line);
		void process_headline(std::string& line);
		void parseHeaders(std::string& line);
		void parseBody(std::string& body);
};
