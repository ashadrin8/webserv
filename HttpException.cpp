#include "HttpException.hpp"

HttpException::HttpException(int err_code, std::string& message) 
	: _code(err_code), _message(message) { };

HttpException::~HttpException() { }

std::string HttpException::getMessage() {
	return _message;
}

int HttpException::getErrCode() {
	return _code;
}