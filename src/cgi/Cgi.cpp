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

// Create pipes.
// Fork.
// Start Python.
// Read its stdout.
// Parse CGI headers and body.
// Build the Response.