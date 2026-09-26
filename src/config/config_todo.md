This folder includes everything to do with configuration parsing

Directive				|	Server Block	|	Location Block
________________________|___________________|__________________
Listen					|		yes			|		no
server_name				|		yes			|		no
location				|		yes			|		no

root					|		yes			|		yes
index					|		yes			|		yes
client_max_body_size	|		yes			|		yes
autoindex				|		yes			|		yes
error_page				|		yes			|		yes
methods					|		yes			|		yes
cgi						|		yes			|		yes
return					|		yes			|		yes

TODO:

Sketchy:
---------- Open Listening Sockets:----------
---------- Listening Socket[0]----------
_fd:            4
IP:PORT:        0.0.0.0:7070
family:         IPv4
Configs:
[]:7070 testing - YOOOHOOOO should check it out

I think its just the debug printing atm...
ListeningSocket::PrintConfigs();

---------- Listening Socket[1]----------
_fd:            5
IP:PORT:        [::]:7070
family          IPv6
Configs:
[]:7070 testing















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


- CGI

MAYBE:
- REDIRECT (external path validation - https://... or http://...)


//////////////////////////////////////////////////////////////////////////////////

DONE:
server {} - default server struct values on construction
server{}; - semi-colon at the end of the server block gets rejected
- listen parsing (host + port);
- root parsing and validation (stat, S_ISDIR(), access)
- Location parsing - inherit from server if not set specifically
- redirect 302 /new-path; 