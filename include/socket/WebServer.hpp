#ifndef WEBSERVER_HPP
#define WEBSERVER_HPP

#include <vector>
#include <poll.h>
#include "Config.hpp"
#include "netdb.h"

class Socket; //forward declaration
class ListeningSocket;
class ClientSocket;

class WebServer
{
    private:
		std::vector<Socket*>			_sockets;
		std::vector<ListeningSocket*>	_listeners;
		std::vector<pollfd>				_fds;
		Config&							_config;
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
};


#endif