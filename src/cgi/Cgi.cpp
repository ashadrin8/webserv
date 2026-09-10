// pipe()     // create communication channel
// fork()     // create child process
// dup2()     // redirect stdin/stdout to the pipe
// execve()   // replace child with CGI program
// close()    // close unused pipe ends
// waitpid()  // <sys/wait.h>
//pipe - OS-managed little buffer/channel
#include "Cgi.hpp"

CgiProcessor::CgiProcessor(const Route& passed_route, 
			const Request& passed_request, Response& passed_response)
			: route(passed_route), request(passed_request), response(passed_response),
			pipe_to_cgi{-1, -1}, pipe_from_cgi{-1, -1} { } //-1 for easier checkups

CgiProcessor::~CgiProcessor() {
	close_pipes();
}

void process_cgi(const Route& route, 
		const Request& request, Response& response) {
	CgiProcessor cgi(route, request, response);
	if (pipe(cgi.pipe_to_cgi) == -1) { //stores the first two unoccupied fds
		std::cerr << "Cgi: problem creating pipes" << std::endl;
		return cgi.cgi_error();
	}
	if (pipe(cgi.pipe_from_cgi) == -1) {
		std::cerr << "Cgi: problem creating pipes" << std::endl;
		return cgi.cgi_error();
	}
	cgi.fork_pid = fork();
	//tables get copied, pipes remain
	if (cgi.fork_pid == -1)
		return cgi.cgi_error();
	else if (cgi.fork_pid > 0) //parent
		cgi.run_parent();
	else  //child
		cgi.run_child();
}

void CgiProcessor::run_parent() {
		close(pipe_to_cgi[0]);
		pipe_to_cgi[0] = -1;
		close(pipe_from_cgi[1]);
		pipe_from_cgi[1] = -1;

		parent_writes();

		char buffer[4096];
		ssize_t bytes_read = 0; //ssize_t - special type for results of read and write
		std::string output;
		while ((bytes_read = read(pipe_from_cgi[0], buffer, sizeof(buffer))) > 0)
			output.append(buffer, bytes_read);
		if (bytes_read == -1) {
			std::cerr << "Error: read in CGI" << std::endl;
			return cgi_error();
		}
		int status;
		pid_t child_waiting = waitpid(fork_pid, &status, 0);
		if (child_waiting == -1) {
			std::cerr << "Error: child failure in CGI" << std::endl;
			return cgi_error();
		}
		if (WIFEXITED(status) && WEXITSTATUS(status) != 0) {
			std::cerr << "Error: child failure in CGI" << std::endl;
			return cgi_error();
		}
		process_output(output);
}

void CgiProcessor::parent_writes() { //because if writes ends up not covering 
	// the whole content - it's still a successful completion. we need to make sure
	int total_written = 0;
	ssize_t bytes_written;
	int content_length;
	auto it = request.headers.find("content-length");
	if (it != request.headers.end())
		content_length = std::stoi(it->second);
	else
		content_length = request.body.size();
	while (total_written < content_length) {
		if ((bytes_written = write(pipe_to_cgi[1], 
				request.body.c_str() + total_written, 
				content_length - total_written)) == -1) {
			std::cerr << "Error: write in CGI" << std::endl;
			return cgi_error();
		}
		total_written += bytes_written;
	}

	close(pipe_to_cgi[1]); // this sends EOF and lets the program stop reading
	pipe_to_cgi[1] = -1;
}

void CgiProcessor::run_child() {
if (dup2(pipe_to_cgi[0], STDIN_FILENO) == -1) {
			std::cerr << "CGI: failed dup2" << std::endl;
			_exit(1);
		}
		if (dup2(pipe_from_cgi[1], STDOUT_FILENO) == -1) {
			std::cerr << "CGI: failed dup2" << std::endl;
			_exit(1);
		}
		close_pipes(); 
		//closing all, because 2 are replaced and other 2 child won't use

		const char* path = "/usr/bin/python3";
		const char *argv[] = {
		"python3",
		route.filesystemPath.c_str(),
		NULL
		};
		//argv - command line arguments we would've typed if we were running it manually
		// char *const *envp = NULL;
		std::vector<std::string> envp = env_table();
		std::vector<const char*> char_envp;
		for (size_t i = 0; i < envp.size(); ++i) {
			char_envp.push_back(envp[i].c_str());
		}
		char_envp.push_back(NULL);
		execve(path, (char *const *)argv, (char *const *)char_envp.data());
		//if it returns it's a mistake so we react here:
		std::cerr << "Error: execve for CGI" << std::endl;
		_exit(1);
}

void CgiProcessor::process_output(std::string& output) {
	size_t separator_size = 4;
	size_t headers_end = output.find("\r\n\r\n"); 
	//but pyton doesn't naturally send it, so we chack for \n\n as well
	if (headers_end == std::string::npos) {
		separator_size = 2;
		headers_end = output.find("\n\n");
		if (headers_end == std::string::npos) {
			std::cerr << "CGI: invalid output" << std::endl;
			return cgi_error();
		}
	}

	std::string headers = output.substr(0, headers_end);
	parse_headers(headers);
	if (response.error == true)
		return;
	response.body = output.substr(headers_end + separator_size);
}

void CgiProcessor::parse_headers(std::string& line) {
	std::string cur_line;
	size_t pos_start = 0;
	size_t pos_end = 0;
	while (pos_end != line.size()) {
		pos_end = line.find("\r\n", pos_start);
		if (pos_end == std::string::npos)
			pos_end = line.size();
		cur_line = line.substr(pos_start, pos_end - pos_start);
		process_line(cur_line);
		if (response.error == true)
			return;
		if (pos_end == line.size())
			break;
		pos_start = pos_end + 2;
	}
}

void CgiProcessor::process_line(std::string& line) {
	//don't know if it's valid, but we consider empty and malformed lines errors
	if (line.empty()) {
		std::cerr << "CGI: empty header line" << std::endl;
		return cgi_error();
	}

	size_t colon = line.find(":");
	if (colon == std::string::npos) {
		std::cerr << "CGI: malformed header line" << std::endl;
		return cgi_error();
	}
	for (size_t i = 0; i < colon; i++) 
		line[i] = std::tolower(line[i]);
	std::string name = trim_spaces(line.substr(0, colon));
	if (name.empty()) {
		std::cerr << "CGI: malformed header line" << std::endl;
		return cgi_error();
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
std::vector<std::string> CgiProcessor::env_table() {
	std::vector<std::string> result;
	std::string method = "REQUEST_METHOD=" + method_enum_to_string(request.method);
	result.push_back(method);
	std::string query = "QUERY_STRING=" + request.query_string;
	result.push_back(query);
	auto it = request.headers.find("content-length");
	if (it != request.headers.end()) {
		std::string content_length = "CONTENT_LENGTH=" + it->second;
		result.push_back(content_length);
	}
	it = request.headers.find("content-type");
	if (it != request.headers.end()) {
		std::string content_type = "CONTENT_TYPE=" + it->second;
		result.push_back(content_type);
	}
	if (route.config != nullptr) { //this if is just for tester file,
		//otherwise we always have a server config
		std::string server_name = "SERVER_NAME=" + route.config->server_name;
		result.push_back(server_name);
		std::string server_port = "SERVER_PORT=" + std::to_string(route.config->port);
		result.push_back(server_port);
	}
	std::string server_protocol = "SERVER_PROTOCOL=" + request.version;
	result.push_back(server_protocol);
	return result;
}

std::string CgiProcessor::method_enum_to_string(Method method) {
	std::string result;
	switch (method) {
		case GET:
			result = "GET";
			break;
		case POST:
			result = "POST";
			break;
		case DELETE:
			result = "DELETE";
			break;
		default:
			result = " ";
			break;
	}
	return result;
}

void CgiProcessor::cgi_error() {
	response.error = true;
	response.status = 500;
}

void CgiProcessor::close_pipes() {
	if (pipe_to_cgi[0] != -1) {
		close(pipe_to_cgi[0]);
		pipe_to_cgi[0] = -1;
	}
	if (pipe_to_cgi[1] != -1) {
		close(pipe_to_cgi[1]);
		pipe_to_cgi[1] = -1;
	}
	if (pipe_from_cgi[0] != -1) {
		close(pipe_from_cgi[0]);
		pipe_from_cgi[0] = -1;
	}
	if (pipe_from_cgi[1] != -1) {
		close(pipe_from_cgi[1]);
		pipe_from_cgi[1] = -1;
	}
}
