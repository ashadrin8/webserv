#ifndef POLL_LOOP_HPP
#define POLL_LOOP_HPP


#include <vector>
#include <poll.h>
#include "../parsing/webserv.hpp"

class Socket; //forward declaration

class PollLoop
{
    private:
    std::vector<Socket*>	_sockets;
    std::vector<pollfd>		_fds;
    Config&					_config;

    public:
	PollLoop(Config& config);
    ~PollLoop();

    void run();
    void add_socket(Socket* socket, short events);
    void remove_socket(size_t fds_index);
    void update_events(int _fd, short events);

    void remove_socket_by_fd(int fd);
    Config& getConfig();


};

#endif