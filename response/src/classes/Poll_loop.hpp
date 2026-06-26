#ifndef POLL_LOOP_HPP
#define POLL_LOOP_HPP


#include <vector>
#include <poll.h>
#include "../parsing/webserv.hpp"

class Socket; //forward declaration

class Poll_loop
{
    private:
    std::vector<Socket*>	_sockets;
    std::vector<pollfd>		_fds;
    Config&					_config;

    public:
	Poll_loop(Config& config);
    void run();
    void add_socket(Socket* socket, short events);
    void remove_socket(size_t fds_index);

};




#endif