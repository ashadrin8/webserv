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

		int	_family;
		std::string _address;
		int	_port;
		std::vector<ServerConfig&> _configs;

		void accept_client(WebServer& server);
		// addrinfo* create_candidates(const std::string& host , int port);
		// bool try_candidate(addrinfo* candidate);

	public:
		ListeningSocket::ListeningSocket(addrinfo& candidate, ServerConfig& configs);
		void add_serv_config(ServerConfig& config);
		// ListeningSocket(ServerConfig& config);
		void handle_events(WebServer& server, short revents);
		std::vector<ServerConfig&> getConfigs() const;


	};

#endif

