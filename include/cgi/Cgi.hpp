#pragma once

#include "Routing.hpp"
#include "Response.hpp"
#include <unistd.h>
#include <sys/wait.h> //for waitpid

void process_cgi(const Route& route, 
		const Request& request, Response& response);

void process_output(std::string& output, Response& response);
void parse_headers(std::string& line, Response& response);
void process_line(std::string& line, Response& response);
std::vector<std::string> env_table(const Route& route, const Request& request);
std::string method_enum_to_string(Method method);

void cgi_error(Response& response);
void close_pipes(int pipe1[], int pipe2[]);