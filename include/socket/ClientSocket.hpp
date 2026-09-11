#ifndef CLIENTSOCKET_HPP
#define CLIENTSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include <string>


class ClientSocket : public Socket
{
	private:
		void handle_read(WebServer& server);
		void handle_write(WebServer& server);
		std::vector<const ServerConfig*> _configs;

	public:
		std::string _requestBuffer;
		std::string _responseBuffer;
		size_t _bytesSent;

		ClientSocket(int fd, std::vector<const ServerConfig*> configs);

		//Poll handler
		void handle_events(WebServer& server, short revents);
		bool request_complete();

		void print_server_names(const std::vector<std::string>& server_names);
		void print_client_socket_config();

		std::vector<const ServerConfig*> getConfigs() const
		{
			return _configs;
		}
};

#endif