/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:26:46 by ashadrin          #+#    #+#             */
/*   Updated: 2026/11/25 21:56:13 by mrazem           ###   ########.fr       */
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
#include "HttpException.hpp"
#include <regex>

Route processRoute(const std::vector<const ServerConfig*>& possible_configs, Request& request) {
	Route route;
	
	route.config = selectServerConfig(request, possible_configs, route);
	if (route.config == nullptr)
		return route;
	
	route.location_config = findLocation(route.config, request);
	route.regex_location = findRegexLocation(route.config, request);
	if (route.location_config == nullptr)
		route.filesystemPath = route.config->root + request.path;

	else {
		std::string filesystem = request.path.substr(route.location_config->path.size());
		if (!filesystem.empty() && filesystem[0] != '/') //insert '/'
			filesystem.insert(0, "/");
		route.filesystemPath = route.location_config->root + filesystem;
		std::cout << "SELECTED LOCATION: " << route.location_config->path << std::endl;
	}
	
	checkingMethods(request, route);
	if (route.errorCode != 0)
		return route;
	std::cout << "method chosen: " << request.methodToString(request.method) << std::endl;
		
	decidingType(route, request);
	std::cout << "TYPE: " << route.type << std::endl;
		
	std::string path = route.filesystemPath;
	if (route.hasIndex) {
		if (route.location_config == nullptr)
			path = path + "/" + route.config->index;
		else
			path = path + "/" + route.location_config->index;
	}
	if (route.type == RETURN_)
		return route; //don't need to check for the path then
	if (!valid_path(path, route, request)) {
		std::cout << "PATH IS INVALID!!" << std::endl;
		// if (route.type == DIRECTORY_LISTING)
		// 	route.errorCode = 403;	
		route.errorCode = 404;
	}
	return route;
}

bool valid_path(std::string& path, Route& route, Request& request) {
	std::string to_resolve; //there might be no file (for POST), so we either pick a full or a part path
	struct stat info;
	std::cout << "FILENAME: " << route.filename << std::endl;
	std::cout << "PATH: " << path << std::endl;
	if (stat(path.c_str(), &info) != 0) { //no file
		if (request.method != POST && route.type != DIRECTORY_LISTING && route.type != CGI) // was letting CGI with no POST fall tru
			return false;
		route.no_file_yet = true;
		size_t slash = path.find_last_of('/');
		if (slash == std::string::npos)
		{
			to_resolve = ".";
			route.filename = path;// wasnt storing path before
		}
		else {
			std::cout << "ELSE branch" << std::endl;
			to_resolve = path.substr(0, slash);
			route.filename = path.substr(slash + 1);
		}
	}
	else
		to_resolve = path;
	std::cout << "to_resolve: " << to_resolve << "\nfilename: " << route.filename << std::endl;
	const char* c_file_path = to_resolve.c_str();
	char* resolved_file_path = realpath(c_file_path, NULL); //allocates memory
	std::cout << "resolved_file_path: " << resolved_file_path << std::endl;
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
	std::cout << "allowed_root: " << allowed_root << std::endl;
	char* absolute_folder_path = realpath((const char*)allowed_root.c_str(), NULL);
	if (absolute_folder_path == NULL) {
		std::cerr << "Routing: couldn't resolve folder path" << std::endl;
		return false;
	}
	
	std::string folder_path = absolute_folder_path;
	free(absolute_folder_path);

	int result = file_path.compare(0, folder_path.size(), folder_path);
	std::cout << "file path: " << file_path << "\nfolder_path: " << folder_path << "\n";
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
		{
			// if (route.config->cgi == true)	
			// 	route.type = CGI;
			// else
				route.type = STATIC_FILE;
		} 
	}
}

void decidingType (Route& route, Request& request) {
	std::cout << "was inside decidingType()" << std::endl;
	if (route.config->return_dir.enabled) {
		route.type = RETURN_;
		route.return_config = &route.config->return_dir;
		return; //if it's on the server level, we don't check further
	}
	if (route.location_config == nullptr) {
		decidingNoLocationType(route);
		return;
	}
	if (route.location_config->return_dir.enabled) {
		route.type = RETURN_;
		route.return_config = &route.location_config->return_dir;
		return;
	}
	// IS CGI and is it a valid extension? -> type = CGI; works for all MEthods not just POST
	if ((route.config->cgi ||
		(route.location_config && route.location_config->cgi) ||
		(route.regex_location && route.regex_location->cgi))
		&& extension_is_registered(route))
	{
		route.type = CGI;
		return;			
	}

	if (request.method == POST)
	{
		route.type = STATIC_FILE;
		return;
	}
	// Is it an actual file?
	struct stat info;
	if (stat(route.filesystemPath.c_str(), &info) == 0)
	{
		if (S_ISDIR(info.st_mode)) // directory?
		{
			if (request.method == GET) {
				std::string indexPath = route.filesystemPath 
				+ "/" + route.location_config->index;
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
				else {
					std::cout << "THE PROBLEM IS IN LISTING NOT FOUND" << std::endl;
					route.errorCode = 404; //listing not found
					return;
				}
			}
		}
		if (S_ISREG(info.st_mode)) // staticfile?
		{
			route.type = STATIC_FILE;
			return;
		}
	}
		// std::cout << "ROUTE DEBUG: base=" << (route.location_config ? route.location_config->path : "none")
        //   << " regex=" << (route.regex_location ? route.regex_location->path : "none")
        //   << " type=" << route.type << std::endl;
	if (route.type == UNKNOWN_ROUTE)
	{
		route.errorCode = 400;
		return;
	}
}

bool extension_is_registered(Route& route) {
	size_t dot = route.filesystemPath.find_last_of('.');//filename was emp
	if (dot == std::string::npos)
		return false;
	std::string extension = route.filesystemPath.substr(dot);// filename was empty?

	auto it = route.config->cgi_interpreters.find(extension);
	if (it != route.config->cgi_interpreters.end())
		return true;
	return false;
}

bool listsMethod(const LocationConfig* location, const std::string method) {
	if (location == nullptr)
		return false;
	for (auto it = location->methods.begin();
		it != location->methods.end(); ++it) {
		if (method == *it)
		return true;
	}
	return false;
}

void checkingMethods(Request& request, Route& route) {

	if (route.location_config == nullptr && route.regex_location == nullptr) {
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

	if (listsMethod(route.location_config, method) 
	|| listsMethod(route.regex_location, method))
		route.methodAllowed = true;
	if (route.methodAllowed == false)
		route.errorCode = 405; //method not allowed
}

bool request_path_matches_regex(std::string& request_path, std::string pattern) {
	return std::regex_search(request_path, std::regex(pattern));
}

const LocationConfig* findRegexLocation(const ServerConfig* server, Request& request) {
	
	auto chosen = server->locations.end();
	
	for (auto it = server->locations.begin();
		it != server->locations.end(); ++it) {
		if (it->is_regex && request_path_matches_regex(request.path, it->path)) {
			chosen = it;
			break;
		}
	}
	
	if (chosen != server->locations.end())
		return &*chosen;
	return nullptr; //if found nothing
}

const LocationConfig* findLocation(const ServerConfig* server, Request& request) {

	auto chosen = server->locations.end();

	for (auto it = server->locations.begin();
		it != server->locations.end(); ++it) {
		if (it->is_regex)
			continue;
		int compare_result = request.path.compare(0, it->path.size(), it->path);

		//what if request: snakes3/billiard, location in config: snakes?
		// if (request.path.size() < it->path.size())
		// 	continue;
		// if (!(request.path.size() == it->path.size() || 
		// 		request.path[it->path.size()] == '/')) //checking the next symbol
		// 	continue;
		
		// it was checking the next character,
		// for example: localhost:8080/anything.bla --- request.path[it->path.size()] == 'a'; not '/'

		if (request.path.size() > it->path.size() && it->path.back() != '/' &&
    		request.path[it->path.size()] != '/')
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

const ServerConfig* selectServerConfig(const Request& req, 
		const std::vector<const ServerConfig*>& client_socket_configs, Route& route)
{
	if (client_socket_configs.empty())
		throw std::runtime_error("ClientSocket has no ServerConfig");
	
	const ServerConfig* default_config = client_socket_configs[0];

	//Headers port and socket port dont match - err 421??
	if (req.port_set && req.host_port != default_config->port) {
		route.errorCode = 421;
		return nullptr;
	}

	for (size_t i = 0; i < client_socket_configs.size(); i++)
	{
		const ServerConfig* config = client_socket_configs[i];
		
		for (size_t j = 0; j < config->server_names.size(); j++)
		{
			if (req.hostname == config->server_names[j])
				return config;
		}
	}
	return default_config; 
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
		case RETURN_:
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
		<< "configs: ";
		for (size_t i = 0; i < route.config->server_names.size(); i++)
		{
			std::cout << route.config->server_names[i] << " ";
		}
		std::cout << std::endl;
		if (route.location_config != nullptr)
			std::cout << "\nlocation: " << route.location_config->root;
		std::cout << "\nfilesystemPath: " << route.filesystemPath
		<< "\ntype: " << string_type
		<< "\nhasIndex: " << route.hasIndex
		<< "\nmethodAllowed: " << route.methodAllowed
		<< "\nautoindexOn: " << route.autoindexOn
		<< "\nerrorCode: " << route.errorCode << std::endl;
}
