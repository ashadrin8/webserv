#pragma once

#include "Routing.hpp"
#include "Response.hpp"
#include <unistd.h>
#include <sys/wait.h> //for waitpid

Response process_cgi(const Route& route, 
		const Request& request, Response& response);