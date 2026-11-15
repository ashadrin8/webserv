#ifndef CLIENTSOCKET_HPP
#define CLIENTSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include "Request.hpp"
#include "Routing.hpp"
#include "Response.hpp"
#include <string>
#include <memory> //for unique_ptr
#include <chrono> //

enum ClientSocketState {
	READING_REQUEST,
	WAITING_FOR_CGI,
	WRITING_RESPONSE,
	FINISHED
};

class CgiProcessor; //forward declaration for the pointer to know it's a class

class ClientSocket : public Socket
{
	private:
		void handle_read(WebServer& server);
		void handle_write(WebServer& server);
		std::vector<const ServerConfig*> _configs;

		void handle_recv_success(const char* buffer, ssize_t bytes, WebServer& server);
		void handle_recv_error(WebServer& server);
		std::chrono::steady_clock::time_point _idleSince;

	public:
		ClientSocketState state;
		Request request;
		Route route;
		Response response;
		std::unique_ptr<CgiProcessor> cgi;


		std::string _requestBuffer;
		std::string _responseBuffer;
		size_t		_bytesSent;
		bool		_keepAlive;

		ClientSocket(int fd, std::vector<const ServerConfig*> configs);
		~ClientSocket();
		//Poll handler
		void handle_events(WebServer& server, short revents);
		bool request_complete(size_t& requestSize);

		void print_server_names(const std::vector<std::string>& server_names);
		void print_client_socket_config();

		void reading_cgi(WebServer& server);
		void reading_done(WebServer& server);
		
		void set_keepAlive(const Request& request);
		void process_buffered_request(WebServer& server);
		void clear_current_request();
		bool is_idle() const;


		std::vector<const ServerConfig*> getConfigs() const
		{
			return _configs;
		}
};

#endif