#ifndef LISTENINGSOCKET_HPP
#define LISTENINGSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include <netdb.h>

// Creates a nonblocking socket, based on the server configuration
class ListeningSocket : public Socket
{
	private:
		ServerConfig& _config;//TODO: turn into a vector so it can support multiple sites on the same ip:port pair
		void accept_client(EventLoop& loop);
		addrinfo* create_candidates(const std::string& host , int port);
		bool try_candidate(addrinfo* candidate);

	public:
		ListeningSocket(ServerConfig& config);
		void handle_events(EventLoop& loop, short revents);
};

#endif

