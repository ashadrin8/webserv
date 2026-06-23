read config
parse host and port
getaddrinfo()
socket()
setsockopt()
fcntl(O_NONBLOCK)
bind()
listen()
add to poll vector
poll loop
accept()
fcntl client(client_fd, O_NONBLOCK)
add client fd to poll
recv until full request
parse request 
build response
send until full send