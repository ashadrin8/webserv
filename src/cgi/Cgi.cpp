// pipe()     // create communication channel
// fork()     // create child process
// dup2()     // redirect stdin/stdout to the pipe
// execve()   // replace child with CGI program
// close()    // close unused pipe ends
// waitpid()  // <sys/wait.h>
//pipe - OS-managed little buffer/channel
#include "Cgi.hpp"
#include <cstring>
#include <signal.h>//SIGKILL

CgiProcessor::CgiProcessor(const Route& passed_route, 
	const Request& passed_request, Response& passed_response, WebServer& passed_server)
	: route(passed_route), 
	request(passed_request), 
	response(passed_response),
	server(passed_server),
	pipe_to_cgi{-1, -1}, 
	pipe_from_cgi{-1, -1}, 
	status(CGI_NOT_STARTED),
	fork_pid(-1),
	read_status(WORKING),
	write_status(WORKING), 
	total_written(0),
	content_length(0)
{ 
				//-1 for easier checkups
	
	// response.error = false; //for testing
	// response.status = 0;
	// response.reason.clear();
	// response.headers.clear();
	// response.body.clear();
	
	auto it = request.headers.find("content-length");
	if (it != request.headers.end() && !it->second.empty())
		content_length = std::stoul(it->second);
	else
		content_length = request.body.size();
}

CgiProcessor::~CgiProcessor() {
		close_pipes();
		if(fork_pid > 0)
		{
			server.register_child(fork_pid);
			fork_pid = -1;
		}
}

void CgiProcessor::process_cgi() {
	std::cout << "CGI: entered processing" << std::endl;
	if (pipe(pipe_to_cgi) == -1) { //stores the first two unoccupied fds
		std::cerr << "Cgi: problem creating pipes" << std::endl;
		return cgi_error();
	}
	if (pipe(pipe_from_cgi) == -1) {
		std::cerr << "Cgi: problem creating pipes" << std::endl;
		close_pipes();
		return cgi_error();
		//potentially already need to close the previous 2 ends?
	}
	startTime = std::chrono::steady_clock::now();
	fork_pid = fork();
	//tables get copied, pipes remain
	if (fork_pid == -1)
	{
		close_pipes();
		return cgi_error();
	}

	status = CGI_RUNNING;
	if (fork_pid > 0) //parent
		run_parent();
	else  //child
		run_child();
}

void CgiProcessor::run_parent() {
		close(pipe_to_cgi[0]);
		pipe_to_cgi[0] = -1;
		close(pipe_from_cgi[1]);
		pipe_from_cgi[1] = -1;
}

void CgiProcessor::wait_for_child() {
	if(fork_pid <= 0)
		return;
	int status = 0;
	pid_t child_waiting = waitpid(fork_pid, &status, WNOHANG); 
		//0 would mean pausing the process until the child exits
		//WNOHANG is checking whether the child has exited and returning immediately if it hasn't
		//pid - child has exited;  0 - child is running;  -1 - error
	if (child_waiting == 0)
		return;
	if (child_waiting == -1) {
		std::cerr << "Error: child failure in CGI" << std::endl;
		return cgi_error();
	}

	fork_pid = -1;//wait pid returned positive pid which means it was successfully reaped -> mark the fork with -1 so no need to track

	if ((WIFEXITED(status) && WEXITSTATUS(status) != 0) || WIFSIGNALED(status)) {
		std::cerr << "Error: child failure in CGI (signal code: " << WTERMSIG(status) << ")" << std::endl;
		return cgi_error();
	}
}

void CgiProcessor::parent_writes() {

	int remaining_to_write = content_length - total_written;
	if (remaining_to_write == 0) {
		write_status = DONE;
		return;
	}

	int write_size = READ_WRITE_BUFFER_SIZE;
	if (remaining_to_write < write_size)
		write_size = remaining_to_write;
	ssize_t bytes_written;
	bytes_written = write(pipe_to_cgi[1], 
				request.body.c_str() + total_written, 
				write_size);
	

	if (bytes_written == -1) {
		std::cerr << "Error: write in CGI" << std::endl;
		write_status = ERROR;
		return cgi_error();
	}
	total_written += bytes_written;
		if (total_written >= static_cast<int>(request.body.size())) {
		// close(pipe_to_cgi[1]);
		// pipe_to_cgi[1] = -1;
		write_status = DONE;
		return;
	}
}

void CgiProcessor::parent_reads() {
	char buffer[READ_WRITE_BUFFER_SIZE];
	ssize_t bytes_read = 0; //ssize_t - special type for results of read and write
	bytes_read = read(pipe_from_cgi[0], buffer, sizeof(buffer));
	if (bytes_read == -1) {
		std::cerr << "Error: read in CGI" << std::endl;
		read_status = ERROR;
		return cgi_error();
	}
	if (bytes_read == 0) {
		std::cerr << "CGI STDOUT EOF DETECTED" << std::endl;
		read_status = DONE;
		return;
	}
	output.append(buffer, bytes_read);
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

		std::string executable = route.filesystemPath;
		if (route.no_file_yet) //if it's only found path till folder
			executable += route.filename; //...we add the filename from the request to still find the interpreter
		std::string interpreter = establish_interpreter(executable);
		if (interpreter.empty()) {
			std::cerr << "CGI: no valid interpreter" << std::endl;
			_exit(1);
		}
		char* absolute_path = realpath(interpreter.c_str(), NULL);
		if (absolute_path == NULL) {
			std::cerr << "CGI: interpreter not found: " << interpreter << std::endl;
			_exit(1);
		}
		interpreter = absolute_path;
		free(absolute_path);

		size_t last_slash = route.filesystemPath.find_last_of('/');
		if (last_slash != std::string::npos) {
			executable = route.filesystemPath.substr(last_slash + 1);
			std::string folder = route.filesystemPath.substr(0, last_slash);
			if (chdir(folder.c_str()) == -1) {
				std::cerr << "CGI: error while entering a folder" << std::endl;
				_exit(1);
			}
		}

		// std::string calculate_path = "/usr/bin/" + interpreter;
		const char* path = interpreter.c_str();
		const char *argv[] = {
		interpreter.c_str(),
		executable.c_str(),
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
		std::cerr << "CGI child: about to exec " << path << std::endl;
		std::cerr << "argv: " << interpreter << ", " << executable << std::endl;
		execve(path, (char *const *)argv, (char *const *)char_envp.data());
		//if it returns it's a mistake so we react here:
		std::cerr << "Error: execve for CGI" << std::endl;
		std::cerr << "execve failed: " << strerror(errno) << " (" << path << ")" << std::endl;
		_exit(1);
}


//once we're done with config parser merge, this should better be a rule from config locations
//or leave like that
std::string CgiProcessor::establish_interpreter(std::string& filename) {
	size_t dot = filename.find_last_of('.');
	if (dot == std::string::npos)
		return "";
	std::string extension = filename.substr(dot);

	auto it = route.config->cgi_interpreters.find(extension);
	if (it != route.config->cgi_interpreters.end())
		return it->second;
	std::cerr << "CGI: couldn't find a suitable interpreter" << std::endl;
	return "";
}

void CgiProcessor::process_output(std::string& output) {
	size_t separator_size = 4;
	newline_separator = "\r\n";
	size_t headers_end = output.find("\r\n\r\n"); 
	//but pyton doesn't naturally send it, so we chack for \n\n as well
	if (headers_end == std::string::npos) {
		separator_size = 2;
		newline_separator = "\n";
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
	std::string output_body = output.substr(headers_end + separator_size);
	response.body = output_body;
	size_t length = response.body.size();
	if (response.headers.find("Content-Length") == response.headers.end())
		response.headers["Content-Length"] = std::to_string(length);
	if (std::stoul(response.headers["Content-Length"]) != length) {
		std::cerr << "CGI: content length doesn't match body length" << std::endl;
		return cgi_error();
	}
	if (response.status == 0) {
		response.status = 200;
		response.reason = getReason(200);
	}
	status = CGI_FINISHED;
	std::cout << "CGI: done processing output!" << std::endl;
}

void CgiProcessor::parse_headers(std::string& line) {
	std::string cur_line;
	size_t pos_start = 0;
	size_t pos_end = 0;
	while (pos_end != line.size()) {
		pos_end = line.find(newline_separator, pos_start);
		if (pos_end == std::string::npos)
			pos_end = line.size();
		cur_line = line.substr(pos_start, pos_end - pos_start);
		process_line(cur_line);
		if (response.error == true)
			return;
		if (pos_end == line.size())
			break;
		pos_start = pos_end + newline_separator.size();
	}
}

// Status - cgi-specific header, containing both the code and the reason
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
	// for (size_t i = 0; i < colon; i++) 
	// 	line[i] = std::tolower(line[i]);
	std::string name = trim_spaces(line.substr(0, colon));
	if (name.empty()) {
		std::cerr << "CGI: malformed header line" << std::endl;
		return cgi_error();
	}
	std::string value = trim_spaces(line.substr(colon + 1));
	if (name == "Status") {
		process_status_line(value);
		if (response.error == true)
			return;
	}
	if (name == "Content-Length") {
		process_content_length(value);
		if (response.error == true)
			return;
	}
	if (name != "Status")
		response.headers[name] = value;
}

void CgiProcessor::process_status_line(std::string& value) {
	if (had_status) {
		std::cerr << "CGI: doubled headers" << std::endl;
		return cgi_error();
	}
	had_status = true;
	std::istringstream stream(value);
	int code;
	std::string reason;
	stream >> code; //automatically converts to int, but we should still check if it fails
	if (stream.fail() || (code < 100 || code > 599 )) {
		std::cerr << "CGI: malformed status header" << std::endl;
		return cgi_error();
	}
	response.status = code;
	std::getline(stream, reason);
	reason = trim_spaces(reason);
	if (reason.empty()) {
		std::cerr << "CGI: malformed status header" << std::endl;
		return cgi_error();
	}
	response.reason = reason;
}

void CgiProcessor::process_content_length(std::string& value) {
	if (response.headers.find("Content-Length") != response.headers.end()) {
		std::cerr << "CGI: doubled content length headers" << std::endl;
		return cgi_error();
	}
	if (!valid_length(value))
		return cgi_error();
	std::istringstream stream(value);
	size_t length;
	stream >> length;
	if (stream.fail()) {
		std::cerr << "CGI: malformed content length header" << std::endl;
		return cgi_error();
	}
	response.headers["Content-Length"] = value;
}

bool CgiProcessor::valid_length(std::string& number) {
	if (number.empty()) {
		std::cerr << "CGI: invalid content length" << std::endl;
		return false;
	}
	for (auto i = number.begin(); i != number.end(); ++i) {
		if (!std::isdigit(*i)) {
			std::cerr << "CGI: invalid content length" << std::endl;
			return false;
		}
	}
	return true;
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
	std::string content_length;
	// if (it != request.headers.end())
	// 	content_length = "CONTENT_LENGTH=" + it->second;
	// else 
	// 	content_length = "CONTENT_LENGTH=" + std::to_string(request.body.size());
	result.push_back("CONTENT_LENGTH=" + std::to_string(request.body.size()));
	it = request.headers.find("content-type");
	if (it != request.headers.end()) {
		std::string content_type = "CONTENT_TYPE=" + it->second;
		result.push_back(content_type);
	}
	if (route.config != nullptr) { //this if is just for tester file,
		//otherwise we always have a server config
		// std::string server_name = "SERVER_NAME=" + route.config->server_name;//picked the first config
		std::string server_name;
		if (route.config->server_names.empty())
			server_name = "SERVER_NAME=localhost";
		else
			server_name = "SERVER_NAME=" + route.config->server_names[0];
		result.push_back(server_name);
		std::string server_port = "SERVER_PORT=" + std::to_string(route.config->port);
		result.push_back(server_port);
	}
	std::string server_protocol = "SERVER_PROTOCOL=" + request.version;
	result.push_back(server_protocol);

	result.push_back("PATH_INFO=" + request.path);
	// result.push_back("SCRIPT_NAME=" + request.path);
	result.push_back("SCRIPT_FILENAME=" + route.filesystemPath);
	result.push_back("GATEWAY_INTERFACE=CGI/1.1");

	for (auto it = request.headers.begin(); it != request.headers.end(); ++it) {
		if (it->first == "content-length")
			continue;
		if (it->first == "content-type")
			continue;
		std::string key_value = header_to_env(it->first, it->second);
		result.push_back(key_value);
	}

	for (const auto& item : result)
    std::cerr << "[" << item << "]" << std::endl;
	return result;
}

std::string CgiProcessor::header_to_env(std::string key, std::string value) {
	std::string key_value;
	std::string key_reformat;
	for (size_t i = 0; i < key.size(); ++i) {
		if (key[i] == '-')
			key_reformat += '_';
		else
			key_reformat += std::toupper(key[i]);
	}
	key_value = "HTTP_" + key_reformat + "=" + value;
	return key_value;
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
	response.reason = getReason(500);
	status = CGI_FAILED;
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

bool CgiProcessor::has_timed_out() const
{
	if ((std::chrono::steady_clock::steady_clock::now() - startTime) >= std::chrono::seconds(30))
		return true;
	return false;
}

void CgiProcessor::terminate_child()
{
	if(fork_pid > 0)
		kill(fork_pid, SIGKILL);
}
