
  ZOMBIES
PID=$(pgrep -n -x webserv)

watch -n 1 "ps -p $PID -o pid,%cpu,rss,vsz; \
echo 'Open FDs:'; \
ls /proc/$PID/fd | wc -l; \
echo 'CGI children:'; \
ps --ppid $PID -o pid,stat,comm"


  Pick by Hostname and IPV4 vs IPV6
curl 127.0.0.1:8081 -H "host: pickme"
curl 127.0.0.1:8081 -H "host: cake.com"

server {
	listen		127.0.0.1:8081;
	server_name pickme.com pickme;
	root		./eval/pick_a_server;
	index		pickme/i_got_picked.html;
}

server {
	listen		127.0.0.1:8081;
	server_name	CaNDdy.com cake.com;
	root		./eval/pick_a_server/cake;
	index		cake.html;
}


curl -v -v6 localhost:8081 -H "pickme_v6.com"
server {
	listen		[::1]:8081;
	server_name pickme_v6.com pickme_v6;
	root		./eval/pick_a_server;
	index		pickme/i_got_picked.html;
}

server {
	listen		[::1]:8081;
	server_name	CaNDdy.com cake.com;
	root		./eval/pick_a_server/cake;
	index		cake.html;
}

  4 servers into -> 2 sockets(one for ipv4 and one for ipv6)


        ==========================================================
        BASIC HTTP METHODS, STATIC FILES, ERRORS AND KEEP-ALIVE
        ==========================================================

        GET index page -> 200
        curl -i http://localhost:6969/

        GET existing static file -> 200
        curl -i http://localhost:6969/page.html

        GET nonexistent file -> 404, custom error page
        curl -i http://localhost:6969/nonexistent.html

        POST forbidden -> 405
        curl -i -d "" http://localhost:6969/

        DELETE forbidden -> 405
        curl -i -X DELETE http://localhost:6969/page.html

        Unknown method -> 405 in our implementation
        curl -i -X CARROT http://localhost:6969/

        HTTP/1.1 persistent connection
        Look for "Re-using existing connection"
        curl -v http://localhost:6969/ http://localhost:6969/page.html

        HTTP/1.0 persistent connection
        curl -v --http1.0 -H "Connection: keep-alive" http://localhost:6969/ http://localhost:6969/page.html

        Explicit connection closure
        curl -v -H "Connection: close" http://localhost:6969/ http://localhost:6969/page.html

        Official Siege availability test
        Use an empty index.html for this test
        Expected: availability > 99.5%
        siege -b -c 50 -t 2m --no-parser http://localhost:6969/

        Longer endurance test
        siege -b -c 50 -t 10m --no-parser http://localhost:6969/


        ==========================================================
        OFFICIAL TESTER CGI
        ==========================================================

        Run official tester from repository root
        ./tester/tester http://localhost:6969

        Generate a 100 MiB request body
        dd if=/dev/zero of=/tmp/body100mb.bin bs=1M count=100

        Large CGI POST -> 200
        curl -i --data-binary @/tmp/body100mb.bin http://localhost:6969/directory/youpi.bla

        Concurrent CGI requests
        siege -b -c 20 -r 10 --no-parser "http://localhost:6969/directory/youpi.bla POST Carrot"

        Large concurrent CGI requests

        siege -b -c 5 -r 2 --no-parser "http://localhost:6969/directory/youpi.bla POST </tmp/body100mb.bin"

        ==========================================================
        POST BODY SIZE LIMIT AND CHUNKED REQUESTS
        ==========================================================

        Empty POST -> 200
        curl -i -d "" http://localhost:6969/post_body

        Normal POST -> 200
        curl -i -d "Carrot" http://localhost:6969/post_body

        99 bytes -> 200
        head -c 99 /dev/zero | curl -i --data-binary @- http://localhost:6969/post_body

        Exactly 100 bytes -> 200
        head -c 100 /dev/zero | curl -i --data-binary @- http://localhost:6969/post_body

        101 bytes -> 413
        head -c 101 /dev/zero | curl -i --data-binary @- http://localhost:6969/post_body

        1000 bytes -> 413
        head -c 1000 /dev/zero | curl -i --data-binary @- http://localhost:6969/post_body

        Chunked request containing 100 bytes -> 200
        head -c 100 /dev/zero | curl -i -H "Transfer-Encoding: chunked" --data-binary @- http://localhost:6969/post_body

        Chunked request containing 101 bytes -> 413
        head -c 101 /dev/zero | curl -i -H "Transfer-Encoding: chunked" --data-binary @- http://localhost:6969/post_body

        Empty chunked request -> 200
        curl -i -H "Transfer-Encoding: chunked" -d "" http://localhost:6969/post_body

        Concurrent valid POST requests
        siege -b -c 50 -r 100 --no-parser "http://localhost:6969/post_body POST Carrot"

        ==========================================================
        DIRECTORY ROUTING AND CUSTOM INDEX
        ==========================================================

        Directory with configured index -> 200
        curl -i http://localhost:6969/directory/

        Direct index request -> 200
        curl -i http://localhost:6969/directory/youpi.bad_extension

        Compare directory response with configured index file
        curl -fsS http://localhost:6969/directory/ -o /tmp/directory_index
        cmp /tmp/directory_index stress_www/directory/youpi.bad_extension

        Nonexistent resource -> 404
        curl -i http://localhost:6969/directory/nop

        Browser test:
        http://localhost:6969/directory/

        ==========================================================
        DIRECTORY LISTING ENABLED
        ==========================================================

        Directory listing -> 200 and HTML list of files
        Directory must not contain a matching index file
        curl -i http://localhost:6969/listing/

        Compare listed files with actual directory contents
        ls -la ./stress_www/listing/

        Browser test:
        http://localhost:6969/listing/
        Click files and subdirectories in the generated listing

      location /listing {
          root ./stress_www/listing;
          methods GET;
          autoindex on;
          cgi off;
      }


        ==========================================================
        DIRECTORY LISTING DISABLED
        ==========================================================

        Directory listing must be forbidden
        Expected: 403 or 404 according to implementation
        Our current router returns 404
        Directory must not contain a matching index file
        curl -i http://localhost:6969/no-listing/

        Browser test:
        http://localhost:6969/no-listing/

      location /no-listing {
          root ./stress_www/listing;
          methods GET;
          autoindex off;
          cgi off;
      }


        ==========================================================
        FILE UPLOAD, RETRIEVAL AND DELETION
        ==========================================================

        Create a new text file -> 201
        curl -i -d "Carrot" http://localhost:6969/upload/eval_test.txt

        Verify actual file creation
        cat ./stress_www/upload/eval_test.txt

        Retrieve uploaded file -> 200, body: Carrot
        curl -i http://localhost:6969/upload/eval_test.txt

        Attempt to overwrite existing file -> 403
        curl -i -d "Potato" http://localhost:6969/upload/eval_test.txt

        Verify original contents remain unchanged
        curl http://localhost:6969/upload/eval_test.txt

        Upload with automatic filename generation -> 201
        curl -i -H "Content-Type: text/plain" -d "Carrot" http://localhost:6969/upload/

        Check generated filename
        ls -lt ./stress_www/upload/	

        Empty file upload -> 201
        curl -i -d "" http://localhost:6969/upload/eval_empty.txt

        Verify zero-byte file
        ls -l ./stress_www/upload/eval_empty.txt

        Generate 1 MiB binary file
        dd if=/dev/urandom of=/tmp/upload_test.bin bs=1M count=1

        Upload binary file -> 201
        curl -i --data-binary @/tmp/upload_test.bin -H "Content-Type: application/octet-stream" http://localhost:6969/upload/eval_binary.bin

        Retrieve binary file
        curl -fsS http://localhost:6969/upload/eval_binary.bin -o /tmp/download_test.bin

        Verify binary integrity
        cmp /tmp/upload_test.bin /tmp/download_test.bin && echo "IDENTICAL"

        Upload into nonexistent parent directory -> 404
        curl -i -d "Carrot" http://localhost:6969/upload/nonexistent/file.txt

        Delete uploaded file -> 204
        curl -i -X DELETE http://localhost:6969/upload/eval_test.txt

        Verify deleted file no longer exists -> 404
        curl -i http://localhost:6969/upload/eval_test.txt

        Verify file is actually gone from disk
        ls -l ./stress_www/upload/

        Delete nonexistent file -> 404
        curl -i -X DELETE http://localhost:6969/upload/nonexistent.txt

        Clean up remaining test files
        curl -i -X DELETE http://localhost:6969/upload/eval_empty.txt
        curl -i -X DELETE http://localhost:6969/upload/eval_binary.bin

        Browser test:
        http://localhost:6969/upload/

        ==========================================================
        LARGE STATIC FILES AND PARTIAL SENDS
        ==========================================================

        Prepare a 1 MiB file if needed
        dd if=/dev/urandom of=stress_www/large/1mb.bin bs=1M count=1

        Download large file -> 200
        curl -fsS http://localhost:6969/large/1mb.bin -o /tmp/large_download.bin

        Verify that no bytes were lost
        cmp stress_www/large/1mb.bin /tmp/large_download.bin && echo "IDENTICAL"

        Slow client test
        Run in one terminal
        curl --limit-rate 50k http://localhost:6969/large/1mb.bin -o /tmp/slow_download.bin

        While the slow download is running, use another terminal
        curl -i --max-time 2 http://localhost:6969/page.html

        Other clients must remain responsive


        ==========================================================
        PYTHON AND SHELL CGI
        ==========================================================

        Basic Python CGI GET -> 200
        curl -i http://localhost:6969/cgi/echo.py

        CGI query string
        curl -i "http://localhost:6969/cgi/echo.py?name=Carrot&age=42"

        Python CGI POST -> 200
        curl -i -d "Carrot" http://localhost:6969/cgi/echo.py

        Empty CGI POST -> 200
        curl -i -d "" http://localhost:6969/cgi/echo.py

        Chunked CGI POST -> 200
        curl -i -H "Transfer-Encoding: chunked" -d "Carrot" http://localhost:6969/cgi/echo.py

        Binary CGI POST
        curl -i --data-binary @/tmp/upload_test.bin -H "Content-Type: application/octet-stream" http://localhost:6969/cgi/echo.py

        Shell CGI -> 200
        curl -i http://localhost:6969/cgi/hello.sh

        CGI working directory test
        Requires cwd.py that prints os.getcwd()
        curl -i http://localhost:6969/cgi/cwd.py
        Expected: absolute path to stress_www/cgi

        Nonexistent CGI script -> error response
        curl -i http://localhost:6969/cgi/nonexistent.py

        CGI returning invalid output -> 500 or 502
        Requires invalid.py
        curl -i http://localhost:6969/cgi/invalid.py


        CGI keep-alive
        curl -v http://localhost:6969/cgi/echo.py http://localhost:6969/page.html

        Concurrent CGI GET
        siege -b -c 20 -r 100 --no-parser http://localhost:6969/cgi/echo.py

        Concurrent CGI POST
        siege -b -c 20 -r 100 --no-parser "http://localhost:6969/cgi/echo.py POST Carrot"

      location /cgi {
          root ./stress_www/cgi;
          methods GET POST;
          client_max_body_size 200M;
          cgi on;
      }


        ==========================================================
        GENERAL STRESS TESTING AND RESOURCE MANAGEMENT
        ==========================================================

        Mixed requests
        siege -b -i -c 50 -t 5m --no-parser -f stress_www/siege_urls.txt

        Long endurance test
        siege -b -i -c 50 -t 30m --no-parser -f stress_www/siege_urls.txt

        For 100% availability testing, exclude intentionally failing
        requests such as endless CGI, forbidden methods and oversized bodies.

        Check that server remains responsive after stress
        curl -i http://localhost:6969/

        Check CPU, memory, open descriptors and CGI children
        watch -n 1 'p=$(pgrep -n -x webserv); ps -p "$p" -o pid,%cpu,rss,vsz; echo "Open FDs:"; ls /proc/$p/fd | wc -l; echo "CGI children:"; ps --ppid "$p" -o pid,stat,etime,cmd'

        Expected after stress:
        - Server still running
        - No zombie processes
        - No abandoned CGI processes
        - File descriptors return to baseline
        - No continuously increasing memory usage
        - Near-zero CPU usage when idle

        Valgrind
        valgrind --leak-check=full --show-leak-kinds=all --track-fds=yes ./webserv etc/stress_www.conf
  }