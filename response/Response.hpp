#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include <map>
#include <iostream>


class Response
{
	public:
		std::string version;
		int status;
		std::string reason;
		std::map<std::string, std::string> headers;
		std::string body;

		std::string buildMeABuffer() const;
};

#endif