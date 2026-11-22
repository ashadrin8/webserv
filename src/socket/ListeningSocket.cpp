#include <poll.h>
#include <netdb.h>
#include <sys/types.h>
#include <sys/socket.h>
#include "ListeningSocket.hpp"
#include "ClientSocket.hpp"
#include "WebServer.hpp"
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include "utils.hpp"
// #include "ServerConfig.hpp"
///////////////////////////////////////////////////////////////////////////////
//SERVER SOCKET

ListeningSocket::ListeningSocket(const addrinfo& candidate, const ServerConfig& config)
: Socket(-1)
{
	// if (store_address_data(candidate) < 0)
	// 	throw std::runtime_error("store_address_data");
	_family = candidate.ai_family;
	if (get_address_data(candidate, _address, _port) < 0)
		throw std::runtime_error("get_address_data");

	_fd = socket(candidate.ai_family, candidate.ai_socktype, candidate.ai_protocol);
	if (_fd < 0)
		throw std::runtime_error(std::string("socket") + std::strerror(errno));
	
	int opt = 1;
	// set socket address to be reusable
	if (setsockopt(_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
		throwSocketError("setsockopt: reuseAddr");

	// set the socket to only handle IPv6 and not sometimes IPv4 as well - IPv4 gets its own listening socket
	if(_family == AF_INET6)
	{
		if(setsockopt(_fd, IPPROTO_IPV6, IPV6_V6ONLY, &opt, sizeof(opt)) < 0)
			throwSocketError("setsockopt: v6 only");
	}

	if (setNonblocking() < 0)
		throwSocketError("setNonBlocking");	
	
	if (bind(_fd, candidate.ai_addr, candidate.ai_addrlen) < 0)
		throwSocketError("bind");
	
	if (listen(_fd, SOMAXCONN) < 0)
		throwSocketError("listen");

	add_serv_config(&config);
}

void ListeningSocket::handle_events(WebServer& server , short revents)
{
	if (revents & POLLIN)
		accept_client(server);
}

void ListeningSocket::accept_client(WebServer& server)
{

	// std::cout << "ListeningSocket::accept_client()" << std::endl;
	int client_fd = accept(_fd, NULL, NULL);
	if (client_fd < 0)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return;
		throw std::runtime_error("accept failed");
	}
	ClientSocket* socket = new ClientSocket(client_fd, _configs);
	if (socket->setNonblocking() < 0)
	{
		delete socket;
		throw std::runtime_error("fcntl failed on client socket");
	}
	server.register_socket(socket, POLLIN);
	std::cout << "mimimimimimi client was accepted" << std::endl;
}


// Check for server_name being already in use for the specific IP:PORT combination (only one Unique ServerName per Listening socket);
void ListeningSocket::validateDuplicateServerNames(const ServerConfig& config)
{
	for (size_t i = 0; i < config.server_names.size(); i++)
	{
		std::string lookup = config.server_names[i];
		
		for (size_t j = 0; j < _configs.size(); j++)
		{
			const ServerConfig& curr = *_configs[j];
			for (size_t k = 0; k < curr.server_names.size(); k++)
			{
				if(curr.server_names[k] == lookup)
					throw ConfigException(std::string("Server_name: '" + lookup + "' already exists for this ListeningSocket"));
			}
		}
	}
}


void ListeningSocket::add_serv_config(const ServerConfig* config)
{
	validateDuplicateServerNames(*config);
	_configs.push_back(config);
}

void ListeningSocket::printConfigs() const
{
	std::cout << "Configs:" << std::endl; 
	for (size_t i = 0; i < _configs.size(); i++)
	{
		const ServerConfig* curr = _configs[i];
		std::cout << "---- " << curr->host << ":" << curr->port << " ----" << std::endl;;
		printServerNames(curr->server_names);
		std::cout << "root: " << curr->root << std::endl;
		std::cout << "index: " << curr->index << std::endl;
		std::cout << "max_size: " << curr->client_max_body_size << std::endl;
		printAutoindex(curr->autoindex);
		printMethods(curr->methods);
		printCGI(curr->cgi);
		// printErrorPages();
		// printLocations();
	}

	
	
}

void ListeningSocket::printSocket() const
{
	std::cout << "_fd:		" << _fd << std::endl;
	if(_family == AF_INET6)
	{
		std::cout << "IP:PORT:	["<< _address << "]:" << _port << std::endl;
		std::cout << "family		" << "IPv6" << std::endl;
	}
	else
	{
		std::cout << "IP:PORT:	" << _address << ":" << _port << std::endl;
		std::cout << "family:		"<< "IPv4" << std::endl;
	}

	printConfigs();


	std::cout << std::endl;
}