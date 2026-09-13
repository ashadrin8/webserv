/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:26:46 by ashadrin          #+#    #+#             */
/*   Updated: 2026/09/14 01:09:02 by mrazem           ###   ########.fr       */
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

//
// the ClientSocket that starts the Request handling process,
// already has all the ServerConfigs relevant to the IP:Port pair inside the std::vector<const ServerConfig*> _configs
// (they get grouped based on the IP:Port,... when parsing the main config)
//
// the only thing that we need to match is the server_name if they are requesting a specific website on that pair
// or potentially serve a default value if there is no name match, and they try to access the IP:Port
// 
// //
// Route processRoute(const Config& config, Request& request) {
// 	Route route;

// 	route.config = findHost(config, request);
// 	if (route.config == nullptr) {
// 		route.errorCode = 404;
// 		return route;
// 	}
// 	route.location_config = findLocation(route.config, request);
// 	if (route.location_config == nullptr)
// 		route.filesystemPath = route.config->root + request.path;

// 	if (route.location_config != nullptr) {
// 		std::string filesystem = request.path.substr(route.location_config->path.size());
// 		route.filesystemPath = route.location_config->root + filesystem;
// 	}
// 	//CHECK IF ROUTE IS VALID?
// 	checkingMethods(request, route);
// 	decidingType(route);
// 	printRoute(route);
// 	return route;
// }

std::string extractHostName(const std::string& host, int socket_port)
{
	std::string hostname;
	int 		port = 0;
	bool		port_set = false;

	if (host.empty())
		throw BadRequest();
	
	//IPv6 branch
	if(host[0] == '[')
	{
		size_t closing_bracket = host.find(']');
		if (closing_bracket == std::string::npos)
			throw BadRequest();
		
		hostname = host.substr(1, closing_bracket - 1);

		if(host[closing_bracket + 1] == ':')
		{
			port = strToSizeT(host.substr(closing_bracket + 2));
			std::cout << "PORT: " << port << std::endl;
			port_set = true;
		}
	}
	else
	{
		size_t colon = host.find(':');
		if (colon != std::string::npos)
		{
			hostname = host.substr(0, colon);
			port = strToSizeT(host.substr(colon + 1));
			port_set = true;
			std::cout << "IPv4 - PORT: " << port << std::endl;
		}
		else
			hostname = host;
	}

	if (port_set && port != socket_port)
		throw BadRequest();
	if (hostname.empty())
		throw BadRequest();
		
	return toLower(hostname);
}


const ServerConfig* selectServerConfig( const Request& req, const std::vector<const ServerConfig*>& client_socket_configs)
{
	std::cout << "selectServerConfig()" << std::endl;
	
	if (client_socket_configs.empty())
		throw std::runtime_error("ClientSocket has no ServerConfig");
	
	const ServerConfig* default_config = client_socket_configs[0];
	auto it = req.headers.find("host");
	if (it == req.headers.end())
		throw BadRequest();


	std::string host = extractHostName(it->second, client_socket_configs[0]->port);
	for (size_t i = 0; i < client_socket_configs.size(); i++)
	{
		const ServerConfig* config = client_socket_configs[i];
		
		for (size_t j = 0; j < config->server_names.size(); j++)
		{
			if (host == config->server_names[j])
				return config;
		}
	}
	return default_config; 
}

const LocationConfig* selectLocationConfig(const Request& req)
{
	(void)req;
	return nullptr;
}


Route processRoute(const std::vector<const ServerConfig*>& possible_configs, Request& request)
{
	Route route;
	std::cout << "Processing ROUTE!!!" << std::endl;

	// route.config =
	
	route.config = selectServerConfig(request, possible_configs);
	route.location_config = selectLocationConfig(request);
	// route.config = possible_configs.find()
	printRoute(route);
	return route;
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
	
	// TOUCHED 
	std::cout << "HOST: " << host << std::endl;
	
	// 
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
		if (hostname != it->server_names[0])//YOHOOOOO
			continue;
		return &*it;
	}
	return nullptr; //if found nothing
}


////
/// DEBUGGING
/// probably doesnt need all the 

void printRoute(Route& route)
{
	std::cout << "---------- Route -----------" << std::endl;
	std::cout << "Path:		" << route.filesystemPath << std::endl;
	std::cout << "Route Type:	" << RouteType(route.type) << std::endl;
	std::cout << "hasIndex:	" << route.hasIndex << std::endl;
	std::cout << "autoIndexOn:	" << route.autoindexOn << std::endl;
	std::cout << "methodAllowd:	" << route.methodAllowed << std::endl;
	std::cout << "errorCode:	" << route.errorCode << std::endl;

}



///
