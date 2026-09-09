#pragma once

#include "Routing.hpp"
#include "Response.hpp"
#include <unistd.h>
#include <sys/wait.h> //for waitpid

class CgiProcessor {
	public:
		const Request& request;
		const Route& route;
		Response& response;

		int pipe_to_cgi[2];
		int pipe_from_cgi[2];

		pid_t fork_pid;

		CgiProcessor(const Route& passed_route, 
			const Request& passed_request, Response& passed_response);
		CgiProcessor(const CgiProcessor& other) = default;
		CgiProcessor& operator=(const CgiProcessor& other) = default;
		~CgiProcessor();

		void run_parent();
		void run_child();

		void parent_writes();

		void process_output(std::string& output);
		void parse_headers(std::string& line);
		void process_line(std::string& line);
		std::vector<std::string> env_table();
		std::string method_enum_to_string(Method method);
		
		void cgi_error();
		void close_pipes();
};

void process_cgi(const Route& route, 
		const Request& request, Response& response);
