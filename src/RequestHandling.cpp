/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestHandling.cpp                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:06:35 by ashadrin          #+#    #+#             */
/*   Updated: 2026/06/23 14:06:36 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "RequestHandling.hpp"


Response handleRequest(Request& req) {
	Response response;
	
	response.version = req.version;
	const std::string root = "./public";
	
	if (req.method == GET) {
		response.status = 200;
		if (req.path == "/")
			req.path = "/index.html";
		std::string path = root + req.path;
		std::ifstream file(path, std::ios::binary);
		if (!file) {
			response.BadResponse(404);
			return response;
		}
		if (access(path.c_str(), R_OK) != 0) {
			response.BadResponse(403);
			return response;
		}
		std::string extension; 
		auto dot = req.path.rfind('.');
		if (dot == std::string::npos)
			extension = "";
		else
			extension = req.path.substr(dot);	
		response.headers["Content-Type"] = getMimeType(extension);
		response.body = std::string((std::istreambuf_iterator<char>(file)),
		std::istreambuf_iterator<char>());
		response.headers["Content-Length"] = std::to_string(response.body.size());
	}
	if (req.method == POST) {
		response.status = 201;
		response.headers["Content-Type"] = "text/plain";
		response.body = "good to hear!";
		response.headers["Content-Length"] = std::to_string(response.body.size());
	}
	if (req.method == DELETE) {
		response.status = 204;
				std::string path = root + req.path;
		//returns 0 at success
		// int removal_result = std::remove(path.c_str());
		// if (removal_result != 0) {
		// 	response.BadResponse(404);
		// 	return response;
		// }
		response.body = "";
		response.headers["Content-Length"] = "0";
	}
	response.reason = getReason(response.status);

	return response;
}