/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   HttpException.cpp                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:52:07 by ashadrin          #+#    #+#             */
/*   Updated: 2026/06/23 10:52:08 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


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