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
#include <dirent.h> //for DIR* and dirent



Response handleRequest(Request& request, Response& response, Route& route) {
	response.version = request.version;
	if (request.method == UNKNOWN) {
		response.BadResponse(405); //method not allowed
		return response;
	}
	// route = processRoute(client_socket_configs, request);
	// if (route.errorCode != 0) {
	// 	response.BadResponse(route.errorCode);
	// 	return response;
	// }
	response.error_pages = &route.config->error_pages;
	if (route.type == RETURN_) {
		processReturn(response, route);
		return response;
	}
	if (route.type == DIRECTORY_LISTING) {
		processListing(route, response, request);
		return response;
	}

	if (route.type == CGI)
		return response;

	if (request.method == GET) {
		handleGet(response, route.filesystemPath);
		if (response.error == true)
			return response;
	}
	//client's sending data and the server needs to do something about it
	else if (request.method == POST) {
		handlePost(response, route, request);
		if (response.error == true)
			return response;
	}
	else if (request.method == DELETE) {
		handleDelete(response, route.filesystemPath);
		if (response.error == true)
			return response;
	}
	response.reason = getReason(response.status);

	return response;
}

void processListing(Route& route, Response& response, Request& request) {
	DIR* folder = opendir(route.filesystemPath.c_str());
	if (folder == nullptr)
	{
		response.BadResponse(403);
		return;
	}

	std::string html;

	html += "<!DOCTYPE html>";
	html += "<html>";
	html += "<head><title>Directory listing</title></heads>";
	html += "<body>";
	html += "<h1>Directory listing</h1>";
	html += "<hr><ul>";

	std::string base = request.path;

	if (base.empty() || base.back() != '/')
    	base += "/";

	struct dirent* pirozhochek;
	while((pirozhochek = readdir(folder)) != nullptr)
	{
		std::string name = pirozhochek->d_name;
		if (name == "." || name == "..")
			continue;

		html += "<li><a href=\"" + base + name + "\">";
        html += name;
        html += "</a></li>";
	}

	closedir(folder);

	html += "</ul><hr>";
	html += "</body></html>";

	response.status = 200;
	response.reason = getReason(response.status);
	response.body = html;
	response.headers["content-type"] = "text/html";
	response.headers["Content-Length"] = std::to_string(response.body.size());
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
		response.headers["content-type"] = getMimeType(extension);
		response.body = std::string((std::istreambuf_iterator<char>(file)),
		std::istreambuf_iterator<char>());
		response.headers["Content-Length"] = std::to_string(response.body.size());
}

void handlePost(Response& response, Route& route, Request& request) {
	
	struct stat info;
	if (route.type == UPLOAD) {
		if (stat(route.filesystemPath.c_str(), &info) == 0
			&& S_ISREG(info.st_mode)) {
			std::cerr << "Error: can't overwrite files with POST" << std::endl;
			response.BadResponse(403); //method not allowed
			return;
		}

		if (stat(route.filesystemPath.c_str(), &info) == 0
			&& S_ISDIR(info.st_mode)) {
			if (route.filename.empty()) {
				std::time_t timestamp = std::time(nullptr); //can break in 2038
				std::string extension = choose_extension(request);
				route.filename = std::to_string(timestamp) + extension;
			}
			route.filesystemPath += "/" + route.filename;
			response.status = 201; //created
		}
		std::ofstream outfile(route.filesystemPath.c_str(), std::ios::binary);
		if (!outfile.is_open()) {
			std::cerr << "Error: couldn't open ofstream in request handling" << std::endl;
			response.BadResponse(500);
			return;
		}
		outfile.write(request.body.data(), request.body.size());
	}

	if (route.type != UPLOAD)
		response.status = 200; //OK

	if (response.headers.find("Content-Length") == response.headers.end())
		response.headers["Content-Length"] = std::to_string(response.body.size());
}

std::string choose_extension(Request& request) {
	if (request.headers.find("content-type") == request.headers.end())
		return ".txt";
	else
		return getExtension(request.headers["content-type"]);
}

void handleDelete(Response& response, const std::string& path) {
	// should check if they have access to delete the file
	response.status = 204;
	std::string directory;
	size_t slash = path.find_last_of("/");
	if (slash == std::string::npos)
		directory = ".";
	else
		directory = path.substr(0, slash);
	if (access(directory.c_str(), W_OK) != 0) {
		response.BadResponse(403); //forbidden
		return;
	}
	int removal_result = std::remove(path.c_str()); //returns 0 at success
	if (removal_result != 0) {
		response.BadResponse(500);
		return;
	} 
	response.body = "";
	response.headers["Content-Length"] = "0";
}

void processReturn(Response& response, Route& route) {
	if (route.return_config->is_redirect)
		response.RedirectResponse(route.return_config->code, 
				route.return_config->new_path);
	else
		response.ReturnResponse(route.return_config->code,
			route.return_config->message);
}