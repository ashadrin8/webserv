#ifndef SOCKET_HPP
#define SOCKET_HPP

#include <sys/socket.h>	//getaddrinfo()
#include <netinet/in.h>	//sockaddr_in, AF_INET, port/address structs
#include <unistd.h>		//close()
#include <fcntl.h>		//fcntl()
#include "webserv.hpp"

//Fwd declarations
class PollLoop;

//Basic Socket class
class Socket
{
	protected:
		int				_fd;

	public:
		Socket(int fd);
		virtual ~Socket();

		int getFd() const;
		virtual void handle_events(PollLoop& loop, short revents) = 0;
		void closeFd();
		int setNonblocking();
};

class ClientSocket : public Socket
{
	private:
		void handle_read(PollLoop& loop);
		void handle_write(PollLoop& loop);

	public:
		std::string _requestBuffer;
		std::string _responseBuffer;
		size_t _bytesSent;

		ClientSocket(int fd)
		: Socket(fd), _bytesSent(0){};

		//Poll handler

		bool request_complete();
		void handle_events(PollLoop& loop, short revents);
};

// Creates a nonblocking socket, based on the server configuration
class ListeningSocket : public Socket
{
	private:
		ServerConfig*	_config;
		void accept_client(PollLoop& loop);

	public:

		ListeningSocket(ServerConfig* config);
		void handle_events(PollLoop& loop, short revents);
};

#endif