/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpException.hpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:52:30 by ashadrin          #+#    #+#             */
/*   Updated: 2026/07/05 14:03:32 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#pragma once

#include <exception>
#include <string>

//types of informatonal responses 
// (all of them get used only by server):
//1xx - informational (non-final responses)
//  100 - continue
//  101 - swiching protocols
//  102 - proccessing
//2xx - success
//  200 - OK
//  201 - created
//3xx - redirect (almost always includes new location in its body)
//  301 - moved permanently  
//  302 - found (temporary redirect)
//  303 - see other
//4xx - client error
//  400 - bad request (number one default error: invalid http format, 
//missing /r/n/r/n, broken request line, ivalid headers, wrong content-length format
//  401 - unauthorized (client didn't provide or provided invalis credentials)
//(missing login token, invalid api key)
//  403 - forbidden
//  404 - not found
//  405 - method not allowed (route exists, but method is wrong)
//  408 - request timeout (client never finished request in time)
//  411 - length required
//  413 - payload too large (body exceeds server limits)
//  415 - unsupported media type
//  429 - too many requests
//5xx - server error
//  500 Internal Server Error
//  501 Not Implemented
//  502 Bad Gateway
//  503 Service Unavailable


class HttpException : public std::exception {
	protected:
		int _code;
		std::string _message;
	public:
		HttpException(int err_code, const std::string& message);
		virtual ~HttpException();
		virtual const char* what() const noexcept override {return _message.c_str();};
		std::string getMessage() const;
		int getErrCode() const;
};

class BadRequest : public HttpException {
	public:
		BadRequest() : HttpException(400, "Bad Request") { };
};

class LengthRequired : public HttpException {
	public:
		LengthRequired() : HttpException(411, "Length Required") { };
};

class NotFound : public HttpException {
	public:
		NotFound() : HttpException(404, "Not Found") { };
};

class PayloadTooLarge : public HttpException {
	public:
		PayloadTooLarge() : HttpException(413, "Payload too large") { };
};

class UnsupportedMediaType : public HttpException {
	public:
		UnsupportedMediaType() : HttpException(415, "Unsupported Media Type") { };
};
