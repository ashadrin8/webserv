#pragma once

#include "Socket.hpp"
#include "Config.hpp"
#include "Cgi.hpp"
#include <string>

enum CgiPipeDirection {
	TO_CGI,
	FROM_CGI
};

class CgiPipe : public Socket {
	public:
		CgiProcessor* processor;
		CgiPipeDirection direction;

		CgiPipe(int fd, CgiPipeDirection pipe_direction);
		~CgiPipe() = default;
		void handle_events(WebServer& server, short revents);
};