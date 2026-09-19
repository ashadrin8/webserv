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

		int									_family;
		std::string							_address;
		int									_port;
		std::vector<const ServerConfig*>	_configs;
		
	public:
		ListeningSocket(const addrinfo& candidate, const ServerConfig& config);
	
		void validateDuplicateServerNames(const ServerConfig& config);
		void add_serv_config(const ServerConfig* config);
		void accept_client(WebServer& server);
		void handle_events(WebServer& server, short revents);
		// ListeningSocket(ServerConfig& config);
		
		//Getters
		const std::vector<const ServerConfig*>& getConfigs() const;
		int getFamily() const {return _family;};
		std::string getAddress() const {return _address;};
		int getPort() const {return _port;};

		void printSocket() const;
		void printConfigs() const;


	};

#endif

