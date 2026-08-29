#ifndef EVENTLOOP_HPP
#define EVENTLOOP_HPP


#include <vector>
#include <poll.h>
#include "Config.hpp"
#include "ServerConfig.hpp"

class Socket; //forward declaration

class EventLoop
{
    private:
    std::vector<Socket*>	_sockets;
    std::vector<pollfd>		_fds;
    Config&					_config;

    public:
	EventLoop(Config& config);
    ~EventLoop();

    void run();
    void add_socket(Socket* socket, short events);
    void remove_socket(size_t fds_index);
    void update_events(int _fd, short events);

    void remove_socket_by_fd(int fd);
    Config& getConfig();


};

#endif