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


Response handleRequest(Request& request, const Config& config) {
	Response response;
	response.version = request.version;
	if (request.method == UNKNOWN) {
		response.BadResponse(405); //method not allowed
		return response;
	}
	Route route = processRoute(config, request);
	if (route.errorCode != 0) {
		response.BadResponse(route.errorCode);
		return response;
	}

	std::string path = route.filesystemPath;
	if (route.hasIndex)
		path += route.config->index;
	if (!valid_path(path, route)) {
		response.BadResponse(403); //forbidden
		return response;
	}

	if (route.type == CGI) {
		process_cgi(route, request, response);
		if (response.error == true)
			response.BadResponse(response.status);
		return response;	
	}

	if (request.method == GET) {
		handleGet(response, path);
		if (response.error == true)
			return response;
	}
	//client's sending data and the server needs to do something about it
	if (request.method == POST) {
		response.status = 201;
		response.headers["Content-Length"] = std::to_string(response.body.size());
	}
	if (request.method == DELETE) {
		response.status = 204;
		int removal_result = std::remove(path.c_str()); //returns 0 at success
		if (removal_result != 0) {
			response.BadResponse(404);
			return response;
		}
		response.body = "";
		response.headers["Content-Length"] = "0";
	}
	response.reason = getReason(response.status);

	return response;
}

bool valid_path(std::string& path, Route& route) {
	const char* c_file_path = path.c_str();
	char* resolved_file_path = realpath(c_file_path, NULL); //allocates memory
	std::string file_path = resolved_file_path;
	free(resolved_file_path);

	size_t end = 0;
	std::string valid_folder;
	if (route.type == CGI) {
		if (file_path.find("/cgi") != std::string::npos)
			end = file_path.find("/cgi") + 3; //like that? maybe def the folder in the header
		valid_folder = "cgi";
	}
	else {
		if (file_path.find("/public") != std::string::npos)
			end = file_path.find("/public") + 6; //?? what if there's same named folder somewhere else
		valid_folder = "public";
	}
	char* absolute_folder_path = realpath((const char*)valid_folder.c_str(), NULL);
	
	std::string folder_path = absolute_folder_path;
	free(absolute_folder_path);

	int result = file_path.compare(0, end, folder_path, 0, end);
	if (result == 0)
		return true;
	std::cerr << "Error: path out of allowed scope" << std::endl;
	return false;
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