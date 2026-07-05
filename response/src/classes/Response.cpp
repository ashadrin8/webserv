
#include "Response.hpp"
#include <sstream>

// HTTP/1.1 404 Not Found		- version, status, reason
// Content-Type: text/html
// Content-Length: 56

// <html>404 Not Found</html>

// std::string Response::GoodResponse(Request& req, std::string& body_part) {
// 	version = req.version;
// 	if (req.method == GET)
// 		status = 200;
// 	if (req.method == POST)
// 		status = 201;
// 	if (req.method == DELETE)
// 		status = 204;

// 	reason = getReason(status);
// 	std::string extension; 
// 	auto dot = req.path.rfind('.');
// 	if (dot == std::string::npos)
// 		extension = "";
// 	else
// 		extension = req.path.substr(dot);
// 	std::cout << "EXTENSION: " << extension << std::endl;	
// 	headers["Content-Type"] = getMimeType(extension);
// 	headers["Content-Length"] = std::to_string(body_part.size());
// 	body = body_part;

// 	return buildMeABuffer();
// }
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


void Response::BadResponse(int error_code) {
	status = error_code;
	reason = getReason(error_code);
	//here we need separate html files for different mistakes
	if (error_code == 404) {
		std::cerr << "404: Not Found" << std::endl;
		body = R"(
		<html>
 		 <body>
   		 <h1>404 Not Found</h1>
 		 </body>
		</html>
		)";
	}
	if (error_code == 403) {
		std::cerr << "403: Forbidden" << std::endl;
		body = R"(
		<html>
 		 <body>
   		 <h1>403 Forbidden</h1>
 		 </body>
		</html>
		)";
	}
}

//serialization - converting an object into a byte stream
std::string Response::buildMeABuffer() const
{
    std::ostringstream oss;

    oss << version << " " << status << " " << reason << "\r\n";

    for (std::map<std::string, std::string>::const_iterator it = headers.begin(); it!= headers.end(); it++)
    {
        oss << it->first << ": " << it->second << "\r\n";
    }
    oss << "\r\n";
    oss << body;

    return oss.str();
}