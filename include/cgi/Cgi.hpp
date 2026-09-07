#pragma once

#include "Routing.hpp"
#include "Response.hpp"
#include <unistd.h>

Response process_cgi(const Route& route, 
		const Request& request, Response& response);