#include "HttpException.hpp"

HttpException::HttpException(int err_code, const std::string& message) 
	: _code(err_code), _message(message) { };

HttpException::~HttpException() { }

std::string HttpException::getMessage() const {
	return _message;
}

int HttpException::getErrCode() const {
	return _code;
}