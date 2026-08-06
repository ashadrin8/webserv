#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <iostream>
#include <unistd.h>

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


int main()
{
	addrinfo hints{};
	hints.ai_family = AF_UNSPEC;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_protocol = IPPROTO_TCP;
	hints.ai_flags = AI_PASSIVE;

	addrinfo* results = nullptr;
	
	short port = 8080;
	std::string service = std::to_string(port);
	
	int status = getaddrinfo(nullptr, service.c_str(), &hints, &results);
	if (status != 0)
	{
		std::cerr << "getai failed: " << gai_strerror(status) << std::endl;
		return 1; 
	}

	print_outcome(hints, results);
	freeaddrinfo(results);

	return 0;
}