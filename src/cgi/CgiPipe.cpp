/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CgiPipe.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 23:19:32 by ashadrin          #+#    #+#             */
/*   Updated: 2026/11/19 13:33:07 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CgiPipe.hpp"
#include "Cgi.hpp"
#include "ClientSocket.hpp"

CgiPipe::CgiPipe(int fd, CgiPipeDirection pipe_direction,
	CgiProcessor* cgi_processor, ClientSocket* client_socket) : Socket(fd) {
	direction = pipe_direction;
	processor = cgi_processor;
	corresponding_client_socket = client_socket;
}


//remove_socket_by_fd()
void CgiPipe::handle_events(WebServer& server, short revents) {
	std::cerr << "CGI pipe fd=" << _fd
              << " direction=" << direction
              << " revents=" << revents << std::endl;
	
	if (direction == TO_CGI && (revents & (POLLERR | POLLHUP | POLLNVAL)))
	{
    	std::cerr << "CGI input pipe failed, revents=" << revents << std::endl;
    	processor->write_status = ERROR;
    	return;
	}
			  
	if (direction == TO_CGI && (revents & POLLOUT)) {
		processor->parent_writes();
		if (processor->write_status == DONE) {
			server.remove_socket_by_fd(_fd);
			return;
		}
		if (processor->write_status == ERROR) {
			server.remove_socket_by_fd(_fd);
			server.remove_socket_by_fd(processor->pipe_from_cgi[0]);
			corresponding_client_socket->reading_done(server);
			return;
		}
	}
	if (direction == FROM_CGI && (revents & (POLLIN | POLLHUP))) {
		//POLLHUP - the other side of the pipe has closed its end
		processor->parent_reads();
		if (processor->read_status == DONE) {
			processor->wait_for_child();
			if (processor->status != CGI_FAILED)
				processor->process_output(processor->output);
			server.remove_socket_by_fd(processor->pipe_to_cgi[1]);
			server.remove_socket_by_fd(_fd);					
			corresponding_client_socket->reading_done(server);
		}
		if (processor->read_status == ERROR) {
			server.remove_socket_by_fd(_fd);
			server.remove_socket_by_fd(processor->pipe_to_cgi[1]);
			corresponding_client_socket->reading_done(server);
		}	
	}
}
