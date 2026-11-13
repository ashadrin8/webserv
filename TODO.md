TODO


- Client Socket - Keep alive for keeping the connection open instead of closing on every response

- Parse Request headers - if they make sense?

- max_body_size: 0; NGINX treats as disable checking (413 error needs a check if its not set to 0 I think)


- KEEP ALIVE:
	should be able to solve 3 cases?
						HTTP/1.1				HTTP/1.0
Connection: close		close					close
Connection: keep-alive	keep					keep
no Connection header	keep					close					

curl -v --http1.0 -h "Connection: close" localhost:8080 localhost:8080
curl -v --http1.1 -h "Connection: close" localhost:8080 localhost:8080

curl -v --http1.0 -h "Connection: keep-alive" localhost:8080 localhost:8080
curl -v --http1.1 -h "Connection: keep-alive" localhost:8080 localhost:8080

curl -v --http1.0 localhost:8080 localhost:8080
curl -v --http1.1 localhost:8080 localhost:8080




DONE

- Bad Request throwing in get_content_lenght() terminates server... YIKES!

- Validate config if all the combinations make sense:
	- access(root_path, R_OK) and autoindex: true