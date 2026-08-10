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

		int							_family;
		std::string					_address;
		int							_port;
		std::vector<ServerConfig*>	_configs;

		int store_address_data (addrinfo& candidate);
		
	public:
		ListeningSocket(addrinfo& candidate, ServerConfig& config);
	
		void add_serv_config(ServerConfig& config);
		void accept_client(WebServer& server);
		void handle_events(WebServer& server, short revents);
		// ListeningSocket(ServerConfig& config);
		
		//Getters
		const std::vector<ServerConfig*>& getConfigs() const;
		int getFamily() const {return _family;};
		std::string getAddress() const {return _address;};
		int getPort() const {return _port;};

	};

#endif

