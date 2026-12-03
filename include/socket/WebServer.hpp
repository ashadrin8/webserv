#ifndef WEBSERVER_HPP
#define WEBSERVER_HPP

#include <vector>
#include <poll.h>
#include "Config.hpp"
#include "netdb.h"
#include <sys/wait.h> //waitpid();

class Socket; //forward declaration
class ListeningSocket;
class ClientSocket;

struct PollEvent
{
    int fd;
    short revents;
    uint64_t registrationId;
};

class WebServer
{
    private:
		std::vector<Socket*>			_sockets;
		std::vector<ListeningSocket*>	_listeners;
		std::vector<pollfd>				_fds;
		Config&							_config;
		std::vector<pid_t>				_pending_children;
		uint64_t						_nextRegistrationId = 1;

		addrinfo* create_candidates(const std::string& host, int port);
		ListeningSocket* find_listener(const addrinfo& candidate);


    public:
		WebServer(Config& config);
		~WebServer();
		void init();
		void run();

		void register_socket(Socket* socket, short events);
		void remove_socket(size_t fds_index);
		void update_events(int _fd, short events);
		void remove_socket_by_fd(int fd);

		void printListeners() const;
		void check_idle();
		Config& getConfig();
		void register_child(pid_t pid);
		void reap_children();
	

};


#endif