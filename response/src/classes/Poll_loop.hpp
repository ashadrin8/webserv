#ifndef POLL_LOOP_HPP
#define POLL_LOOP_HPP


#include <vector>
#include "Socket.hpp"
#include <poll.h>

class Poll_loop
{
    private:
    std::vector<Socket*> _sockets;
    std::vector<pollfd> _fds;
    // std::vector<Config> _configs;

    public:
    void run();
    void add_socket(Socket* socket, short events);
    void remove_socket(size_t fds_index);

};




#endif