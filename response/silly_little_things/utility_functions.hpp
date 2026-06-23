#ifndef UTILITY_FUNCTIONS_HPP
#define UTILITY_FUNCTIONS_HPP

#include <vector>
#include <netinet/in.h>//sockaddr_in, AF_INET, port/address structs
#include <arpa/inet.h>//inet_ntop, IP conversion
#include <iostream>

void print_socket(int sfd);
void poll_revent(short revents);
void print_poll_revents(std::vector<pollfd>& fds);

void print_client(Client& c);

template <typename T>
void print_socket_vec(const std::vector<T>& vec)
{
	std::cout << "*** Socket Vector ***" << std::endl;
	std::cout << "{";
	for (auto it = vec.begin(); it != vec.end(); it++)
	{
		// std::cout << *it << std::endl;
		// print_socket((*it).fd);
		std::cout << (*it).fd;
		if (it != vec.end() - 1)
			std::cout << ", ";
		}
		std::cout << "}" << std::endl;
}

template <typename K>
void print_map(std::map<K , Client>& map)
{
	std::cout << "*** Client-Map ***" << std::endl;
	std::cout << "{" << std::endl;

	for(auto it = map.begin(); it != map.end(); ++it)
	{
		std::cout << "(	" << it->first << ":";
		print_client(it->second);
		std::cout << ")";
		if (it != std::prev(map.end()))
			std::cout << ",";
		std::cout << std::endl;
	}
	std::cout << "}" << std::endl;
}

void close_client(std::vector<pollfd>& fds, std::map<int, Client>& clients, size_t& i);




#endif