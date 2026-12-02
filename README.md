# webserv

*This project has been created as part of the 42 curriculum by ashadrin, mrazem*

## Description
Webserv is a lightweight HTTP/1.1 web server written in C++ as part of the 42 curriculum. The goal is to understand how web servers work by implementing the essential pieces ourselves: accepting TCP connections, parsing HTTP requests, selecting the appropriate configuration and route, producing HTTP responses, and handling multiple clients without blocking on each connection.

The server uses an event-driven architecture based on poll() and supports both static content and dynamic responses through the Common Gateway Interface (CGI).

## Instructions
Requirements
- A Unix-like environment with POSIX sockets and poll() (Linux recommended)
- A C++ compiler and make
- Any interpreters referenced in the chosen configuration (for example, Python 3 or /bin/sh)
Compilation
From the repository root:
make
This builds the webserv executable.

Execution
Launch the server with a configuration file:
./webserv <path-to-config-file>
For example, to run the project's stress-test configuration:
./webserv etc/stress_test.conf
Configuration paths and document roots should be resolved relative to the directory from which the server is launched; running it from the repository root is recommended.

With a configuration that listens on port 8080, open http://localhost:8080/ in your browser.

### cURL
c URL is a command line HTTP client that opens a connection to the server, sends the request we prescribe it and prints the response body to the terminal.

#### Common flags
##### -v verbose (long output format)
curl -v http://localhost:8080/
##### -X <METHOD> (specifies the HTTP method)
curl -X POST -d "Hello World" http://localhost:8080/
##### -H "Header-name: header-value" (set specific header)
curl -H "Connection: close" http://localhost:8080/


## Resources
Documentation and references
- Beej's Guide to Network Programming: sockets, address resolution, TCP connections, and I/O multiplexing.
- RFC 9110 — HTTP Semantics: request methods, response codes, headers, and HTTP behavior.
- RFC 9112 — HTTP/1.1: HTTP/1.1 message framing and connection handling.
- RFC 3875 — CGI/1.1: the interface between web servers and external CGI programs.
- Linux poll(2) manual: event monitoring for multiple file descriptors.
- Linux socket(7) manual: socket behavior and options.
- Linux getaddrinfo(3) manual: IPv4/IPv6 address resolution and socket setup.
- HTTP SERVER in C++: https://www.youtube.com/watch?v=CKgNHc9YNe0&
- C++ Web Server from Scratch: https://www.youtube.com/watch?v=YwHErWJIh6Y


### AI usage
ChatGPT and Claude.ai were used as a learning, review, and debugging aid throughout development, especially for stress testing and creating this readme, mostly...