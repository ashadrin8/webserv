#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <iostream>
#include <unistd.h>
#include "Config.hpp"
#include "Socket.hpp"
#include "ListeningSocket.hpp"
#include "WebServer.hpp"


std::string print_fam(int family)
{
	std::string result;

	switch(family)
	{
		case AF_INET:
			result = "AF_INET";
			break;
		case AF_INET6:
			result = "AF_INET6";
			break;
		case AF_UNSPEC:
			result = "AF_UNSPEC";
			break;
		default:
			result = "UKNOWN";
	}

	return result;
}

void print_outcome(addrinfo& hints, addrinfo* results)
{

	std::cout << "--------------RESULTS----------------" << std::endl;
	for (addrinfo* curr = results; curr != nullptr; curr = curr->ai_next)
	{
		std::cout << "curr->ai_family: " << print_fam(curr->ai_family) << std::endl;
		std::cout << "curr->ai_socktype: " << curr->ai_socktype << std::endl;
		std::cout << "curr->ai_protocol: " << curr->ai_protocol << std::endl;
		std::cout << "curr->ai_addrlen: " << curr->ai_addrlen << std::endl;
		std::cout << "curr->ai_flags: " << curr->ai_flags << std::endl;

		char host[NI_MAXHOST];
		char service[NI_MAXSERV];
	
		int gni_status = getnameinfo(curr->ai_addr, curr->ai_addrlen, host, sizeof(host), service, sizeof(service), NI_NUMERICHOST | NI_NUMERICSERV);
		if (gni_status != 0)
		{
			std::cerr << "getnameinfo failed: " << gai_strerror(gni_status) << std::endl;
			continue;
		}
		std::cout << "Address:	" << host << std::endl;
		std::cout << "Port:	" << service << std::endl;

		int socket_fd = socket(curr->ai_family, curr->ai_socktype, curr->ai_protocol);

		if (socket_fd == -1)
		{
			std::cerr << "socket" << std::endl;
			continue;
		}

		std::cout << "Socket created, fd: " << socket_fd << std::endl;
		close(socket_fd);
	}
	
	std::cout << "--------------HINTS----------------" << std::endl;
	std::cout << "hints.ai_family: " << hints.ai_family << std::endl;
	std::cout << "hints.ai_socktype: " << hints.ai_socktype << std::endl;
	std::cout << "hints.ai_protocol: " << hints.ai_protocol << std::endl;
	std::cout << "hints.ai_addrlen: " << hints.ai_addrlen << std::endl;
	std::cout << "hints.ai_flags: " << hints.ai_flags << std::endl;



}
void fake_config(Config &config)
{
	ServerConfig fake_server;	
	fake_server.port = 8080;
	fake_server.host = "::1";
	fake_server.server_name = "localhost";
	fake_server.root = "./www";
	fake_server.index = "index.html";
	fake_server.client_max_body_size = 1000000;
	fake_server.error_pages[404] = "./errors/404.html";

	LocationConfig fake_loc;
	fake_loc.path = "/";
	fake_loc.methods.push_back("GET");
	fake_loc.methods.push_back("POST");
	fake_loc.methods.push_back("DELETE");
	fake_loc.autoindex = false;
	
	fake_server.locations.push_back(fake_loc);
	config.servers.push_back(fake_server);

	ServerConfig fake_server_2;	
	fake_server_2.port = 6969;
	fake_server_2.host = "127.0.0.69";
	fake_server_2.server_name = "get_nuddles";
	fake_server_2.root = "./www";
	fake_server_2.index = "index.html";
	fake_server_2.client_max_body_size = 1000000;
	fake_server_2.error_pages[404] = "./errors/404.html";
	fake_server_2.error_pages[69] = "./errors/69.html";

	LocationConfig fake_loc_2;
	fake_loc_2.path = "/";
	fake_loc_2.methods.push_back("GET");
	fake_loc_2.autoindex = false;
	
	fake_server_2.locations.push_back(fake_loc_2);

	config.servers.push_back(fake_server_2);
}

int main()
{
	Config config;
	fake_config(config);

	try
	{
		EventLoop main_loop(config);
		ListeningSocket* srv_1 = new ListeningSocket(config.servers[0]);
		ListeningSocket* srv_2 = new ListeningSocket(config.servers[1]);
		main_loop.add_socket(srv_1, POLLIN);
		main_loop.add_socket(srv_2, POLLIN);
		main_loop.run();
	}
	catch(const std::exception& e)
	{
		std::cerr << e.what() << '\n';
	}
	return 0;
}


// int main()
// {
// 	addrinfo hints{};
// 	hints.ai_family = AF_UNSPEC;
// 	hints.ai_socktype = SOCK_STREAM;
// 	hints.ai_protocol = IPPROTO_TCP;
// 	hints.ai_flags = AI_PASSIVE;

// 	addrinfo* results = nullptr;
	
// 	short port = 8080;
// 	std::string service = std::to_string(port);
	
// 	int status = getaddrinfo(nullptr, service.c_str(), &hints, &results);
// 	if (status != 0)
// 	{
// 		std::cerr << "getai failed: " << gai_strerror(status) << std::endl;
// 		return 1; 
// 	}

// 	print_outcome(hints, results);
// 	freeaddrinfo(results);

// 	return 0;
// }