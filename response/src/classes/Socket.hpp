#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <sys/socket.h>	//getaddrinfo()
#include <netinet/in.h>	//sockaddr_in, AF_INET, port/address structs
#include <unistd.h>		//close()
#include <fcntl.h>		//fcntl()

#include "webserv.hpp"

//Basic Socket class
class Socket
{
	protected:
		int				_fd;

	public:
		Socket(int fd);
		virtual ~Socket();

		int getFD() const;
		virtual void handle_read() = 0;
		void closeFd();
		int setNonblocking();
};

// class ClientSocket : public Socket
// {
// 	public:
// 		ClientSocket(int fd);
// 		~ClientSocket();
// 		void handle_read();
// };

// Creates a nonblocking socket, based on the server configuration
class ServerSocket : public Socket
{
	private:
		Server_config*	_config;

	public:
		ServerSocket(Server_config* config);
		void handle_read();
};

#endif