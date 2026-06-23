#include <vector>
#include <map>
#include <poll.h>//pollfd
#include <unistd.h>//close()
#include "Client.hpp"
#include "utility_functions.hpp"


void close_client(std::vector<pollfd>& fds, std::map<int, Client>& clients, size_t& i)
{
	int fd = fds[i].fd;
	
	std::cout << fd << " closed" << std::endl;
	
	close(fd);
	fds.erase(fds.begin() + i);
	// print_socket_vec(fds);
	clients.erase(fd);
	i--;
	// print_map(clients);
}