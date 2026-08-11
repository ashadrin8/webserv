This folder includes everything to do with configuration parsing

TODO:

PORT PARSING
	-empty
		listen ;
	-only decimals
		listen 555a5;
	-between 1 and 65535
		listen 0;

listen 8080;    # valid
listen 80;      # valid
listen 65535;   # valid

listen 0;       # reject
listen 65536;   # reject
listen 80abc;   # reject
listen -80;     # reject
listen 80.5;    # reject
listen;         # reject
listen 8080     # reject: missing semicolon
listen 789;		# fails on bind: 

MULTIPLE ENTRIES OF THE SAME THING?
root
xxxx
xxxx
xxxx
root


HOST PARSING
names? localhost - GETADDRINFO on socket creation with hints?
inet_pton for conversion, returns

BEFORE 1PM:
- implement hints for ipv4 and ipv6 with getaddrinfo!
- parse listen and host correctly with the new struct


WEBSERV class init()
1. resolve host + port with getaddrinfo()
2. loop through every returned candidate
3. identify the candidate's actual endpoint
   - address family
   - IP address
   - port
4. check whether you already have a ListeningSocket for that endpoint
5. if yes:
	  add this ServerConfig to that listener's config vector
6. if no:
	  create a new ListeningSocket for that candidate
	  add this ServerConfig to it
	  add the listener to poll

//////////////////////////////////////////////////////////////////////////////////

DONE:
server {} - default server struct values on construction
server{}; - semi-colon at the end of the server block gets rejected
