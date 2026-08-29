#ifndef LISTENINGSOCKET_HPP
#define LISTENINGSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include "ServerConfig.hpp"

// Creates a nonblocking socket, based on the server configuration
class ListeningSocket : public Socket
{
	private:
		ServerConfig& _config;//TODO: turn into a vector so it can support multiple sites on the same ip:port pair
		void accept_client(EventLoop& loop);
		Config& _full_config;

	public:
		ListeningSocket(ServerConfig& config, Config& full_config);
		void handle_events(EventLoop& loop, short revents);
};

#endif

