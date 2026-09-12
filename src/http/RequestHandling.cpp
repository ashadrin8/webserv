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

Response handleRequest(Request& req, const std::vector<const ServerConfig*>& client_socket_configs)
{
// Response handleRequest(Request& req, const Config& config) {
	Response response;
	
	Route route = processRoute(client_socket_configs, req);
	if (route.errorCode != 0) {
		response.BadResponse(route.errorCode);
		return response;
	}
	response.version = req.version;
	// if (route.type == CGI) {
	// 	process_cgi(route, req, response);
	// 	if (response.error == true)
	// 		response.BadResponse(response.status);
	// 	return response;	
	// }
	std::string path = route.filesystemPath;
	if (route.hasIndex)
		path += "/" + route.config->index;
	
	if (req.method == GET) {
		handleGet(response, path);
		if (response.error == true)
			return response;
	}

	if (req.method == POST) {
		response.status = 201;
		response.headers["Content-Type"] = "text/plain";
		response.body = "good to hear!";
		response.headers["Content-Length"] = std::to_string(response.body.size());
	}
	if (req.method == DELETE) {
		response.status = 204;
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

void handleGet(Response& response, const std::string& path) {
		response.status = 200;
		std::ifstream file(path, std::ios::binary);
		if (!file) {
			response.BadResponse(404);
			return;
		}
		if (access(path.c_str(), R_OK) != 0) {
			response.BadResponse(403);
			return;
		}
		std::string extension; 
		auto dot = path.rfind('.');
		if (dot == std::string::npos)
			extension = "";
		else
			extension = path.substr(dot);	
		response.headers["Content-Type"] = getMimeType(extension);
		response.body = std::string((std::istreambuf_iterator<char>(file)),
		std::istreambuf_iterator<char>());
		response.headers["Content-Length"] = std::to_string(response.body.size());
}