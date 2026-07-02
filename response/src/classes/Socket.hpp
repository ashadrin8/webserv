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
		const ServerConfig&		_config;

	public:
		std::string _requestBuffer;
		std::string _responseBuffer;
		size_t _bytesSent;

		ClientSocket(int fd, ServerConfig& config);

		//Poll handler
		void handle_events(PollLoop& loop, short revents);
		bool request_complete();

		const ServerConfig& getConfig() const
		{
			return _config;
		}
};

// Creates a nonblocking socket, based on the server configuration
class ListeningSocket : public Socket
{
	private:
		ServerConfig&	_config;//TODO: turn into a vector so it can support multiple sites on the same ip:port pair
		void accept_client(PollLoop& loop);

	public:
		ListeningSocket(ServerConfig& config);
		void handle_events(PollLoop& loop, short revents);
};

#endif