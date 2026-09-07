1. Parse a request targeting /cgi-bin/test.py.
2. Detect the CGI script from its extension/path.
3. Create the required environment variables.
4. fork(), connect pipes to stdin/stdout, then execve().
5. Write the request body to stdin.
6. Read the script’s output and turn it into an HTTP response.