#ifndef LISTENINGSOCKET_HPP
#define LISTENINGSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include <netdb.h>
#include <vector>

// Creates a nonblocking socket, based on the server configuration
class ListeningSocket : public Socket
{
	private:
		void accept_client(EventLoop& loop);
		// addrinfo* create_candidates(const std::string& host , int port);
		// bool try_candidate(addrinfo* candidate);

	public:
		std::vector<ServerConfig&> _configs;
		ListeningSocket(ServerConfig& config);
		void handle_events(EventLoop& loop, short revents);
		std::vector<ServerConfig&> getConfigs() const;
};

#endif

