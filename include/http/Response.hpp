#ifndef RESPONSE_HPP
#define RESPONSE_HPP

# include <map>
# include <iostream>
# include "Request.hpp"
# include "MimeTypes.hpp"
# include "utils.hpp"
# include <fstream> //for reading error files


class Response
{
	public:
		std::string version;
		int status = 0;
		std::string reason;
		std::map<std::string, std::string> headers;
		std::string body;

		std::string buildMeABuffer() const;
		// void GoodResponse(Request& req, std::string& body_part);
		bool error = false;
		const std::map<int, std::string>* error_pages = nullptr;

		Response();
		
		void BadResponse(int error_code);
		void ReturnResponse(int code, std::string message); 
		void RedirectResponse(int code, std::string url);
		void print();
};

#endif