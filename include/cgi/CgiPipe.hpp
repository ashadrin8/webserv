#pragma once

#include "Socket.hpp"
#include "Config.hpp"
#include <string>

enum CgiPipeDirection {
	TO_CGI,
	FROM_CGI
};

class CgiProcessor; //forward declaration to avoid circular dependencies

class ClientSocket;

class CgiPipe : public Socket {
	public:
		CgiProcessor* processor;
		CgiPipeDirection direction;
		ClientSocket* corresponding_client_socket;

		CgiPipe(int fd, CgiPipeDirection pipe_direction, 
			CgiProcessor* cgi_processor, ClientSocket* client_socket);
		~CgiPipe() = default;
		void handle_events(WebServer& server, short revents);
};