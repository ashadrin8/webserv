
#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <sys/socket.h>	//getaddrinfo()
#include <netinet/in.h>	//sockaddr_in, AF_INET, port/address structs
#include <unistd.h>		//close()
#include <fcntl.h>		//fcntl()
#include "Config.hpp"

//Fwd declarations
class WebServer;

//Basic Socket class
class Socket
{
	protected:
		int				_fd;

	public:
		Socket(int fd);
		virtual ~Socket();

		int getFd() const;
		virtual void handle_events(WebServer& server, short revents) = 0;
		void closeFd();
		int setNonblocking();
		void throwSocketError(const std::string& function);
};


#endif