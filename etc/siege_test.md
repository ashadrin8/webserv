~/siege/siege.conf
connection: close or keep-alive

MANDATORY:
siege -b -c 50 -t 1m --no-parser http://localhost:8080/

2. CONCURRENT CLIENTS
siege -b -c 10 -t 30s --no-parser http://localhost:8080/
siege -b -c 50 -t 30s --no-parser http://localhost:8080/
siege -b -c 100 -t 30s --no-parser http://localhost:8080/
siege -b -c 200 -t 30s --no-parser http://localhost:8080/
siege -b -c 250 -t 30s --no-parser http://localhost:8080/


3. KEEP-ALIVE vs CLOSE
siege -b -c 50 -t 1m --no-parser \
-H "Connection: keep-alive" http://localhost:8080/

siege -b -c 50 -t 1m --no-parser \
-H "Connection: close" http://localhost:8080/


4. POST body size validation
python3 -c 'print("A"*99, end="")' > /tmp/body99.txt
python3 -c 'print("A"*100, end="")' > /tmp/body100.txt
python3 -c 'print("A"*101, end="")' > /tmp/body101.txt

dd if=/dev/zero of=/tmp/body1mb.bin bs=1M count=1

VALID
siege -b -c 20 -r 100 --no-parser \
"http://localhost:8080/post_body POST </tmp/body99.txt"

siege -b -c 20 -r 100 --no-parser \
"http://localhost:8080/post_body POST </tmp/body100.txt"


INVALID
siege -b -c 20 -r 10 --no-parser \
"http://localhost:8080/post_body POST </tmp/body101.txt"

siege -b -c 20 -r 10 --no-parser \
"http://localhost:8080/post_body POST </tmp/body1mb.bin"

/
FD LEAKS: keepAlive
siege -b -i -c 50 -t 5m --no-parser -f stress_www/siege_urls.txt


/// ZOMBIES
PID=$(pgrep -n -x webserv)

watch -n 1 "ps -p $PID -o pid,%cpu,rss,vsz; \
echo 'Open FDs:'; \
ls /proc/$PID/fd | wc -l; \
echo 'CGI children:'; \
ps --ppid $PID -o pid,stat,comm"