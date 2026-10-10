#pragma once

#include "Socket.hpp"
#include "Config.hpp"
#include <string>

class CgiPipe : public Socket {

	CgiPipe();
	~CgiPipe();
	void handle_events(WebServer& server, short revents);
};