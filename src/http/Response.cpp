
#include "Response.hpp"
#include <sstream>

// HTTP/1.1 404 Not Found		- version, status, reason
// Content-Type: text/html
// Content-Length: 56

Response::Response() : version("HTTP/1.1") { } 
//HTTP/1.1 - persistent connections by default, Host header required, widely used

void Response::BadResponse(int error_code) {
	error = true;
	status = error_code;
	reason = getReason(error_code);
	headers["Content-Type"] = "text/html";

	std::string error_file_path;

	if (error_pages) {
		std::map<int, std::string>::const_iterator it;
		it = error_pages->find(error_code);
		if (it != error_pages->end()) {
			error_file_path = it->second;
		}
	}
	if (error_file_path.empty())
		error_file_path = "errors/error" 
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
	headers["Content-Length"] = std::to_string(body.size());
	file.close();
}

void Response::ReturnResponse(int code, std::string message) {
	status = code;
	reason = getReason(code);
	headers["Content-Type"] = "text/plain";
	if (message.empty()) {
		headers["Content-Length"] = "0";
		body = "";
	}
	else {
		headers["Content-Length"] = std::to_string(message.size());
		body = message;
	}
}

void Response::RedirectResponse(int code, std::string url) {
	status = code;
	reason = getReason(code);
	headers["Location"] = url;
	headers["Content-Length"] = "0"; //for safety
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