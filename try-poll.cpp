//HTTP POLLING - application state

// short polling - the client periodically sends requests regardless of whether anything has changed
//  server responses immediately
//  connection closes after every response
//  most requests return the absense of changes

// long polling - the client initiates communication, but the server delays its response until something
//happens

// web sockets - once the connection between the client and the server is established, both can 
//send messages whenever they want
//   persistent tcp connection
//   full duplex communication
//   lowest latency



// POLL() SYSCALL - for checking fd readiness

//multiclienting: 
			// poll
			// non-blocking sockets
			// client lifecycle
			// connection closing
			// timeouts

//int poll(struct pollfd *fds, nfds_t nfds, int timeout);
		// watches a list of fds 
		//(struct pollfd {int fd; short events; short revents})
				// events are bit flags
				// POLLIN - there is data avaliable to read
				// POLLOUT - writing will not block
				// POLLERR - an error occcured on the fd
				// POLLHUP - hang up (connection closed by peer)
				// POLLNVAL - invalid file descriptor
			//can also be combined: events = POLLIN | POLLOUT;
			//events - what we care about, revents - what has happened
		//nfds - the number of entries in the array
		//timeout the time of waiting (-1 - infinity, 0 - no waiting, one check, >0 - milliseconds)
	//poll() returns the number of fds that have events


	//clear revents in the end