
#include "Response.hpp"
#include <sstream>

// HTTP/1.1 404 Not Found		- version, status, reason
// Content-Type: text/html
// Content-Length: 56

void Response::BadResponse(int error_code) {
	error = true;
	status = error_code;
	reason = getReason(error_code);
	headers["content-type"] = "text/html";

	std::string error_file_path = "errors/error" 
		+ std::to_string(error_code) + ".html";

	std::ifstream file(error_file_path);
	if (!file.is_open()) {
		std::cerr << "couldn't open the html error file" << std::endl;
		if (status == 500)
			return;
		return BadResponse(500);
	}
	std::stringstream buffer;
	//rdbuf() gets the inner buffer of an ifstrem to pass it as a whole
	//we need a stringstream because ifstream cannot be stored in a string diectly
	buffer << file.rdbuf();

	body = buffer.str(); //we still need to bring it to a string
	headers["content-length"] = std::to_string(body.size());
	file.close();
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

void Response::print() {
	std::cout << "RESPONSE:\n"
		<< "\nversion: " << version
		<< "\nstatus: " << status
		<< "\nreason: " << reason
		<< "\nheaders:\n";
	// range-based for
	for (const auto &kv : headers) {
		std::cout << "  " << kv.first << ": " << kv.second << "\n";
	}
	std::cout << "body:\n" << body;
}