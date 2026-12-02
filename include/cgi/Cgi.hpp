#pragma once

#include "Routing.hpp"
#include "Response.hpp"
#include "WebServer.hpp"
#include <unistd.h>
#include <sys/wait.h> //for waitpid
#include <string>
#include "CgiPipe.hpp"
#include <chrono>

#define READ_WRITE_BUFFER_SIZE 4096

enum rw_status {
	WORKING,
	DONE,
	ERROR
};

//ordinary(unscoped) enums intruduce variables into the surrounding scope
//could use a scoped "enum class" if wanted to address everything scopewise
enum cgi_status {
	CGI_NOT_STARTED,
	CGI_RUNNING,
	CGI_FINISHED,
	CGI_FAILED
};

class CgiProcessor {
	public:
		const Route& route;
		const Request& request;
		Response& response;
		WebServer& server;

		int	pipe_to_cgi[2];		//pipe_to_cgi[1];
		int	pipe_from_cgi[2];	//pipe_from_cgi[0];

		cgi_status status;

		pid_t fork_pid;
		std::string output;

		rw_status read_status;
		rw_status write_status;
		int total_written;
		size_t content_length;

		bool had_status = false;
		std::string newline_separator;
		std::chrono::steady_clock::time_point startTime;
		std::chrono::seconds	cgi_time_limit;


		CgiProcessor(const Route& passed_route, 
			const Request& passed_request, Response& passed_response, WebServer& passed_server);

		~CgiProcessor();

		void process_cgi();

		void run_parent();
		void run_child();

		// void polling_read_write();
		void parent_writes();
		void parent_reads();
		void wait_for_child();

		std::string establish_interpreter(std::string& filename);

		void process_output(std::string& output);
		void parse_headers(std::string& line);
		void process_line(std::string& line);
		void process_status_line(std::string& value);
		void process_content_length(std::string& value);
		bool valid_length(std::string& number);

		std::vector<std::string> env_table();
		std::string header_to_env(std::string key, std::string value);
		std::string method_enum_to_string(Method method);
		bool		has_timed_out() const;
		void terminate_child();

		void cgi_error();
		void close_pipes();
};
