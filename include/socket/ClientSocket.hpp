#ifndef CLIENTSOCKET_HPP
#define CLIENTSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include "ServerConfig.hpp"
#include <string>

class ClientSocket : public Socket
{
	private:
		void handle_read(EventLoop& loop);
		void handle_write(EventLoop& loop);
		const ServerConfig&		_config;
		const Config&			_full_config;

	public:
		std::string _requestBuffer;
		std::string _responseBuffer;
		size_t _bytesSent;

		ClientSocket(int fd, const ServerConfig& config, const Config& full_config);

		//Poll handler
		void handle_events(EventLoop& loop, short revents);
		bool request_complete();

		const ServerConfig& getConfig() const
		{
			return _config;
		}
};

#endif