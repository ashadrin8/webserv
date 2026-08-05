This folder includes everything to do with configuration parsing

TODO:

PORT PARSING
	-empty
		listen ;
	-only decimals
		listen 555a5;
	-between 1 and 65535
		listen 0;

listen 8080;     # valid
listen 80;       # valid
listen 65535;    # valid

listen 0;        # reject
listen 65536;    # reject
listen 80abc;    # reject
listen -80;      # reject
listen 80.5;     # reject
listen;          # reject
listen 8080      # reject: missing semicolon


MULTIPLE ENTRIES OF THE SAME THING?
root
xxxx
xxxx
xxxx
root


//////////////////////////////////////////////////////////////////////////////////

DONE:
server {} - default server struct values on construction
server{}; - semi-colon at the end of the server block gets rejected
