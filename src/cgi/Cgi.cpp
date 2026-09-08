#include "Cgi.hpp"

// pipe()     // create communication channel
// fork()     // create child process
// dup2()     // redirect stdin/stdout to the pipe
// execve()   // replace child with CGI program
// close()    // close unused pipe ends
// waitpid()  // <sys/wait.h>
//pipe - OS-managed little buffer/channel

Response process_cgi(const Route& route, 
		const Request& request, Response& response) {
	int status;
	int pipe_to_cgi[2];
	int pipe_from_cgi[2];
	pipe(pipe_to_cgi); //stores the first two unoccupied fds
	pipe(pipe_from_cgi);
	pid_t cgi_pid = fork();
	//table sget copied, pipes remain
	if (cgi_pid == -1) {
		response.BadResponse(500); //internal server error
		return response;
	}
	else if (cgi_pid > 0) { //parent
		close(pipe_to_cgi[0]);
		close(pipe_from_cgi[1]);

		write(pipe_to_cgi[1], request.body.c_str(), request.body.size());
		 // !!!!loops for longer bodies
		close(pipe_to_cgi[1]); // this sends EOF and lets the program stop reading
		char buffer;
		std::string output;
		while (read(pipe_from_cgi[0], &buffer, 1) > 0)
			output.push_back(buffer);
		waitpid(cgi_pid, &status, 0);
	}
	else { //child
		dup2(pipe_to_cgi[0], STDIN_FILENO);
		dup2(pipe_from_cgi[1], STDOUT_FILENO);

		close(pipe_to_cgi[0]); //already replaced
		close(pipe_from_cgi[1]);

		close(pipe_to_cgi[1]); // child won't use them
		close(pipe_from_cgi[0]);

		const char* path = "/usr/bin/python3";
		const char *argv[] = {
		"python3",
		route.filesystemPath.c_str(),
		NULL
		};
		//argv - command line arguments we would've typed if we were running it manually
		char *const *envp = NULL;
		execve(path, (char *const *)argv, envp);
	}
}



void process_output(std::string& output, Response& response) {
	size_t headers_end = output.find("\r\n\r\n");
	if (headers_end == std::string::npos) {
		std::cerr << "CGI: invalid output" << std::endl;
		response.error = true;
		response.status = 500;
		return;
	}

	std::string headers = output.substr(0, headers_end);
	parse_headers(headers, response);
	if (response.error == true)
		return;
	response.body = output.substr(headers_end + 4);
}

void parse_headers(std::string& line, Response& response) {
	std::string cur_line;
	size_t pos_start = 0;
	size_t pos_end = 0;
	while (pos_end != line.size()) {
		pos_end = line.find("\r\n", pos_start);
		if (pos_end == std::string::npos)
			pos_end = line.size();
		cur_line = line.substr(pos_start, pos_end - pos_start);
		process_line(cur_line, response);
		if (response.error == true)
			return;
		if (pos_end == line.size())
			break;
		pos_start = pos_end + 2;
	}
}

void process_line(std::string& line, Response& response) {
	//don't know if it's valid, but we consider empty and malformed lines errors
	if (line.empty()) {
		std::cerr << "CGI: empty header line" << std::endl;
		response.error = true;
		response.status = 500;
		return;
	}

	size_t colon = line.find(":");
	if (colon == std::string::npos) {
		std::cerr << "CGI: malformed header line" << std::endl;
		response.error = true;
		response.status = 500;
		return;
	}
	for (size_t i = 0; i < colon; i++) 
		line[i] = std::tolower(line[i]);
	std::string name = trim_spaces(line.substr(0, colon));
	if (name.empty()) {
		std::cerr << "CGI: malformed header line" << std::endl;
		response.error = true;
		response.status = 500;
		return;
	}
	std::string value = trim_spaces(line.substr(colon + 1));
	response.headers[name] = value;
}

// REQUEST_METHOD=POST
// QUERY_STRING=foo=bar
// CONTENT_LENGTH=42
// CONTENT_TYPE=application/x-www-form-urlencoded
// SCRIPT_NAME=/cgi-bin/test.py
// PATH_INFO=/cgi-bin/test.py
// SERVER_NAME=localhost
// SERVER_PORT=8080
// SERVER_PROTOCOL=HTTP/1.1
// GATEWAY_INTERFACE=CGI/1.1

//communicating to the program what context the html request is running in
char *const *env_table(const Route& route, Request& request) {

}