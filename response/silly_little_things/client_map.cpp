#include <map>
#include <iostream>
#include "Client.hpp"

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

void print_client(Client& c)
{
	std::cout << "(fd: " << c.fd << "," << std::endl;
	std::cout << "	requestBuffer:	" << "\"" << c.requestBuffer <<"\","<< std::endl;
	std::cout << "	responseBuffer:	" << "\"" << c.responseBuffer <<"\""<< std::endl;
	std::cout << "	bytesSent:	" << c.bytesSent <<")"<< std::endl;
}

// int main()
// {
// 	std::map<int, Client> map;
// 	Client neg;
// 	map[neg.fd] = neg;
// 	map[1] = Client(1);
// 	map[99] = Client(99);
// 	map[13] = Client(13);

// 	for (auto it = map.begin(); it != map.end(); it++)
// 	{
// 		it->second.responseBuffer = "this is the RESPONSE buffer";
// 		it->second.requestBuffer = "this is the REQUEST buffer";
// 		it->second.bytesSent = it->second.responseBuffer.size();
// 	}
// 	// print_client(map[0]);
// 	// print_client(map[1]);

// 	print_map(map);

// 	return 0;
// }