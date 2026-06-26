#ifndef REQUEST_HPP
#define REQUEST_HPP

#include <iostream>
#include <map>


class Request
{
    public:
        std::string method;
        std::string target;
        std::string version;
        std::map<std::string, std::string> headers;
        std::string body;

        // Response fillResponse(const Request& req);
};


#endif