TODO


- Client Socket - Keep alive for keeping the connection open instead of closing on every response

- Parse Request headers - if they make sense?

- max_body_size: 0; NGINX treats as disable checking (413 error needs a check if its not set to 0 I think)







DONE

- Bad Request throwing in get_content_lenght() terminates server... YIKES!

- Validate config if all the combinations make sense:
	- access(root_path, R_OK) and autoindex: true