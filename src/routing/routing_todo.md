location matching based on config rules and opening correct files?

- which server 
- root
- filesystem path
- type of route 
	(static file, 
		cgi, 
		redirect (if it's 3xx, browser fills a new request 
			and refinds the file by itself), 
		directory listing (if autoindexation is on))
~ file or dir - if dir, then if indexation, if no indexation and no index.html, then error
- if the method is allowed
- if cgi 