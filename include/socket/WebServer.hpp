#ifndef WEBSERVER_HPP
#define WEBSERVER_HPP


#include <vector>
#include <poll.h>
#include "Config.hpp"
#include "netdb.h"

class Socket; //forward declaration

class WebServer
{
    private:
    std::vector<Socket*>	_sockets;
    std::vector<Socket*>	_listeners;
    std::vector<pollfd>		_fds;
    Config&					_config;

    public:
	WebServer(Config& config);
    ~WebServer();

    void init();
    addrinfo* create_candidates(const std::string& host, int port);
    bool WebServer::isValidHost(addrinfo* candidate);


    void add_socket(Socket* socket, short events);
    void remove_socket(size_t fds_index);
    void update_events(int _fd, short events);
    void remove_socket_by_fd(int fd);
    void run();

    Config& getConfig();
};



#endif