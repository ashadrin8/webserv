#ifndef CLIENTSOCKET_HPP
#define CLIENTSOCKET_HPP

#include "Socket.hpp"
#include "Config.hpp"
#include "Request.hpp"
#include "Routing.hpp"
#include "Response.hpp"
#include <string>
#include <memory> //for unique_ptr


#define CLIENT_MAX_BODY_SIZE (200000000)
// #define CLIENT_MAX_BODY_SIZE (1024*1024)
#define CLIENT_TESTING_BODY_SIZE (1000)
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
		size_t		_current_header_end;
		size_t		_current_req_size;
		size_t		_bytesRecv;

		ClientSocket(int fd, std::vector<const ServerConfig*> configs);
		~ClientSocket();
		//Poll handler
		void handle_events(WebServer& server, short revents);
		bool headers_complete();
		bool headers_analyzed = false;
		bool routing_done = false;
		bool request_complete();
		void decode_chunked();

		void print_server_names(const std::vector<std::string>& server_names);
		void print_client_socket_config();

		void reading_cgi(WebServer& server);
		void reading_done(WebServer& server);
		
		void set_keepAlive(const Request& request);
		void process_buffered_request(WebServer& server);
		void clear_current_request();
		bool is_idle() const;
		bool cgi_timed_out() const;

		void cleanup_cgi(WebServer& server, bool terminate = false);


		std::vector<const ServerConfig*> getConfigs() const
		{
			return _configs;
		}
};

#endif