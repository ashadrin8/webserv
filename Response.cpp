
#include "Response.hpp"
#include <sstream>

// HTTP/1.1 404 Not Found		- version, status, reason
// Content-Type: text/html
// Content-Length: 56

// <html>404 Not Found</html>

std::string Response::GoodResponse(Request& req, std::string& body_part) {
	version = req.version;
	if (req.method == GET)
		status = 200;
	if (req.method == POST)
		status = 201;
	if (req.method == DELETE)
		status = 204;

	reason = getReason(status);
	std::string extension; 
	auto dot = req.path.rfind('.');
	if (dot == std::string::npos)
		extension = "";
	else
		extension = req.path.substr(dot);
	std::cout << "EXTENSION: " << extension << std::endl;	
	headers["Content-Type"] = getMimeType(extension);
	std::cout << "MIME: " << headers["Content-Type"] << std::endl;
	headers["Content-Length"] = std::to_string(body_part.size());
	body = body_part;

	return buildMeABuffer();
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