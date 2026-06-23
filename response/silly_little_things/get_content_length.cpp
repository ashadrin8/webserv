#include <iostream>

size_t get_content_length(std::string& headers)
{
	std::string key = "Content-Length:";
	std::string::size_type position = headers.find(key);//TODO: should parse case insensitive

	if (position == std::string::npos)
		return 0;

	position += key.length();
	size_t header_len = headers.size();

	while(position < header_len && (headers[position] == ' ' || headers[position] == '\t'))
		position++;
	

	size_t line_end = headers.find("\r\n", position);
	if (line_end == std::string::npos)
		line_end = header_len;

	std::string value = headers.substr(position, line_end - position);
	// std::cout << "CONTENT LENGTH: " << headers[position + 0] << std::endl;
	// std::cout << "CONTENT LENGTH: " << headers[position + 1] << std::endl;
	// std::cout << "CONTENT LENGTH: " << headers[position + 2] << std::endl;
	// std::cout << "CONTENT LENGTH: " << headers[position + 3] << std::endl;
	// std::cout << value << std::endl;

	// (void)headers;
	return strtoul(value.c_str(), NULL, 10);
}

bool request_complete(std::string& requestBuffer)
{
	std::string::size_type header_end = requestBuffer.find("\r\n\r\n");
	if (header_end == std::string::npos)
		return false;

	size_t body_start = header_end + 4;// + "\r\n\r\n"
	std::string headers = requestBuffer.substr(0, header_end);
	size_t content_length = get_content_length(headers);

	// std::cout << "Body_start: " << body_start << std::endl;
	// std::cout << "Content_len: " << content_length << std::endl;
	// std::cout << "Total request len: " << body_start + content_length << std::endl;
	return (requestBuffer.size() >= body_start + content_length);
}


int main()
{
	std::string requestBuffer =
	"GET / HTTP/1.1\r\n"
    "Host: localhost\r\n"
    "Content-Length: 5"
	"\r\n\r\n";

	std::string requestBuffer_2 =
	"GET / HTTP/1.1\r\n"
    "Host: localhost\r\n"
    "Content-Len: 5"
	"\r\n\r\n";

	std::cout << request_complete(requestBuffer) << std::endl;
	std::cout << request_complete(requestBuffer_2) << std::endl;

	return 0;
}