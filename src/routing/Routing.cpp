/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:26:46 by ashadrin          #+#    #+#             */
/*   Updated: 2026/08/28 16:19:13 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// the router should only answer four questions, in this order. 
// First, which server should handle the request. 
// Second, which location block is the best match, usually by longest prefix. 
// Third, what filesystem path or special route type that implies. 
// Fourth, whether the method is allowed. If the answer is a directory, 
// then the router decides whether there is an index file, whether autoindex 
// is on, or whether it should fail.
#include "Routing.hpp"

Route processRoute(const std::vector<const ServerConfig*>& possible_configs, Request& request) {
	Route route;
	
	route.config = selectServerConfig(request, possible_configs);
	route.location_config = findLocation(route.config, request);
	if (route.location_config == nullptr)
		route.filesystemPath = route.config->root + request.path;

	if (route.location_config != nullptr) {
		std::string filesystem = request.path.substr(route.location_config->path.size());
		route.filesystemPath = route.location_config->root + filesystem;
	}
	checkingMethods(request, route);
	decidingType(route);
	std::string path = route.filesystemPath;
	if (route.hasIndex)
		path += route.config->index;
	if (!valid_path(path, route, request)) {
		route.errorCode = 403; //forbidden
	}
	return route;
}

bool valid_path(std::string& path, Route& route, Request& request) {
	std::string to_resolve; //there might be no file (for POST), so we either pick a full or a part path
	struct stat info;
	if (stat(path.c_str(), &info) != 0) { //no file
		if (request.method != POST)
			return false;
		route.no_file_yet = true;
		size_t slash = path.find_last_of('/');
		if (slash == std::string::npos)
			to_resolve = ".";
		else {
			to_resolve = path.substr(0, slash);
			route.filename = path.substr(slash + 1);
		}
	}
	else
		to_resolve = path;

	const char* c_file_path = to_resolve.c_str();
	char* resolved_file_path = realpath(c_file_path, NULL); //allocates memory
	if (resolved_file_path == NULL) {
		std::cerr << "Routing: couldn't resolve file path" << std::endl;
		return false;
	}
	std::string file_path = resolved_file_path;
	free(resolved_file_path);  

	std::string allowed_root;
	if (route.location_config != nullptr) {
		allowed_root = route.location_config->root;
	}
	else {
		allowed_root = route.config->root;
	}
	char* absolute_folder_path = realpath((const char*)allowed_root.c_str(), NULL);
	if (absolute_folder_path == NULL) {
		std::cerr << "Routing: couldn't resolve folder path" << std::endl;
		return false;
	}
	
	std::string folder_path = absolute_folder_path;
	free(absolute_folder_path);

	int result = file_path.compare(0, folder_path.size(), folder_path);
	if (file_path == folder_path || (result == 0 && file_path[folder_path.size()] == '/')) {
		route.filesystemPath = file_path;
		return true;
	}
	std::cerr << "Error: path out of allowed scope" << std::endl;
	return false;
}

void decidingNoLocationType(Route& route) {
	struct stat info;
	if (stat(route.filesystemPath.c_str(), &info) == 0) {
		if (S_ISDIR(info.st_mode)) {
			std::string indexPath = route.filesystemPath 
				+ "/" + route.config->index;
			struct stat index_file;
			if (stat(indexPath.c_str(), &index_file) == 0) {
				if (S_ISREG(index_file.st_mode)) {
					route.type = STATIC_FILE;
					route.hasIndex = true;
				}
			}
		}
		if (S_ISREG(info.st_mode)) 
			route.type = STATIC_FILE;
	}
}

void decidingType (Route& route) {
	if (route.location_config == nullptr) {
		decidingNoLocationType(route);
		return;
	}
	if (route.location_config->redirect.code != 0)
		route.type = REDIRECT;
	struct stat info;
	if (stat(route.filesystemPath.c_str(), &info) == 0) {
		if (S_ISDIR(info.st_mode)) {
			std::string indexPath = route.filesystemPath 
			+ "/" + route.config->index;
			struct stat index_file;
			if (stat(indexPath.c_str(), &index_file) == 0) {
				if (S_ISREG(index_file.st_mode)) {
					route.type = STATIC_FILE;
					route.hasIndex = true;
				}
		}
		else if (route.location_config->autoindex == true) {
				route.type = DIRECTORY_LISTING;
				route.autoindexOn = true;
		}
		else 
				route.errorCode = 403; //forbidden (no access to dir listing)
		}
		if (S_ISREG(info.st_mode)) {
			if (route.location_config->cgi == true)
				route.type = CGI;
			else
				route.type = STATIC_FILE;
		}
	}
}

void checkingMethods(Request& request, Route& route) {

	if (route.location_config == nullptr) {
		route.methodAllowed = true;
		return;
	}
	std::string method;
	switch (request.method) {
		case GET:
			method = "GET";
			break;
		case POST:
			method = "POST";
			break;
		case DELETE:
			method = "DELETE";
			break;
		default:
			break;
	}

	for (auto it = route.location_config->methods.begin();
			it != route.location_config->methods.end(); ++it) {
		if (method == *it)
			route.methodAllowed = true;
	}
	if (route.methodAllowed == false)
		route.errorCode = 405; //method not allowed
}

const LocationConfig* findLocation(const ServerConfig* server, Request& request) {

	auto chosen = server->locations.end();

	for (auto it = server->locations.begin();
		it != server->locations.end(); ++it) {
		int compare_result = request.path.compare(0, it->path.size(), it->path);

		//what if request: snakes3/billiard, location in config: snakes?
		if (request.path.size() < it->path.size())
			continue;
		if (!(request.path.size() == it->path.size() || 
				request.path[it->path.size()] == '/')) //checking the next symbol
			continue;
		
		size_t chosen_size = 0;
		if (chosen != server->locations.end())
			chosen_size = chosen->path.size();
		if (compare_result == 0 && it->path.size() > chosen_size)
			chosen = it;
	}
	if (chosen != server->locations.end())
		return &*chosen;
	return nullptr; //if found nothing
}

const ServerConfig* findHost(const Config& config, Request& request) {
	std::string hostname;
	int port = 0;
	//sentinel value;
	bool port_given = false;
	std::string host = request.headers["host"];

	auto colon = host.find(':');
	if (colon == std::string::npos) {
		hostname = host;
	}
	else {
		hostname = host.substr(0, colon);
		port = std::atoi(host.substr(colon + 1).c_str());
		port_given = true;
	}
	
	for (auto it = config.servers.begin(); 
		it != config.servers.end(); ++it) {
		if (port_given && port != it->port)
			continue;
		if (hostname != it->server_name)
			continue;
		return &*it;
	}
	return nullptr; //if found nothing
}

void print_route(const Route& route) {
	std::string string_type;
	switch (route.type) {
		case STATIC_FILE:
			string_type = "STATIC_FILE";
			break;
		case CGI:
			string_type = "CGI";
			break;
		case REDIRECT:
			string_type = "REDIRECT";
			break;
		case DIRECTORY_LISTING:
			string_type = "DIRECTORY_LISTING";
			break;
		default:
			string_type = "UNKNOWN_ROUTE";
			break;
	}
	std::cout << "PRINTING ROUTE:\n"
		<< "config:" << route.config->server_name;
		if (route.location_config != nullptr)
			std::cout << "\nlocation: " << route.location_config->root;
		std::cout <<"\nfilesystemPath: " << route.filesystemPath
		<<"\ntype: " << string_type
		<<"\nhasIndex: " << route.hasIndex
		<<"\nmethodAllowed: " << route.methodAllowed
		<<"\nautoindexOn: " << route.autoindexOn
		<<"\nerrorCode: " << route.errorCode << std::endl;
}

bool valid_path(std::string& path, Route& route, Request& request) {
	std::string to_resolve; //there might be no file (for POST), so we either pick a full or a part path
	struct stat info;
	if (stat(path.c_str(), &info) != 0) { //no file
		if (request.method != POST)
			return false;
		route.no_file_yet = true;
		size_t slash = path.find_last_of('/');
		if (slash == std::string::npos)
			to_resolve = ".";
		else {
			to_resolve = path.substr(0, slash);
			route.filename = path.substr(slash + 1);
		}
	}
	else
		to_resolve = path;

	const char* c_file_path = to_resolve.c_str();
	char* resolved_file_path = realpath(c_file_path, NULL); //allocates memory
	if (resolved_file_path == NULL) {
		std::cerr << "Routing: couldn't resolve file path" << std::endl;
		return false;
	}
	std::string file_path = resolved_file_path;
	free(resolved_file_path);  

	std::string allowed_root;
	if (route.location_config != nullptr) {
		allowed_root = route.location_config->root;
	}
	else {
		allowed_root = route.config->root;
	}
	char* absolute_folder_path = realpath((const char*)allowed_root.c_str(), NULL);
	if (absolute_folder_path == NULL) {
		std::cerr << "Routing: couldn't resolve folder path" << std::endl;
		return false;
	}
	
	std::string folder_path = absolute_folder_path;
	free(absolute_folder_path);

	int result = file_path.compare(0, folder_path.size(), folder_path);
	if (file_path == folder_path || (result == 0 && file_path[folder_path.size()] == '/')) {
		route.filesystemPath = file_path;
		return true;
	}
	std::cerr << "Error: path out of allowed scope" << std::endl;
	return false;
}