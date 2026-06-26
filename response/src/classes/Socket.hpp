#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <sys/socket.h>	//getaddrinfo()
#include <netinet/in.h>	//sockaddr_in, AF_INET, port/address structs
#include <unistd.h>		//close()
#include <fcntl.h>		//fcntl()
#include "Poll_loop.hpp"

#include "../parsing/webserv.hpp"

//Basic Socket class
class Socket
{
	protected:
		int				_fd;

	public:
		Socket(int fd);
		virtual ~Socket();

		int getFd() const;
		virtual void handle_read(Poll_loop& loop) = 0;
		virtual void handle_write(Poll_loop& loop) = 0;
		void closeFd();
		int setNonblocking();
};

class ClientSocket : public Socket
{
	public:
		ClientSocket();
		ClientSocket(int fd);
		void handle_read(Poll_loop& poll_loop);
		void handle_write(Poll_loop& poll_loop);
};

// Creates a nonblocking socket, based on the server configuration
class ServerSocket : public Socket
{
	private:
		Server_config*	_config;

	public:
		ServerSocket(Server_config* config);
		void handle_read(Poll_loop& poll_loop);
		void handle_write(Poll_loop& poll_loop);
};

#endif