/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CgiPipe.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 23:19:32 by ashadrin          #+#    #+#             */
/*   Updated: 2026/12/03 12:59:42 by mrazem           ###   ########.fr       */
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
	Socket::setNonblocking();
}

void CgiPipe::handle_events(WebServer& server, short revents) {
	ClientSocket* client = corresponding_client_socket;
	
	if (direction == TO_CGI && (revents & (POLLERR | POLLHUP | POLLNVAL)))
	{
    	std::cerr << "CGI input pipe failed, revents=" << revents << std::endl;
    	processor->write_status = ERROR;
		client->response.BadResponse(500);
		client->reading_done(server);
    	return;
	}
			  
	if (direction == TO_CGI && (revents & POLLOUT)) {
		processor->parent_writes();
		if (processor->write_status == DONE) {
			server.remove_socket_by_fd(_fd);
			return;
		}
		if (processor->write_status == ERROR) { 
			client->response.BadResponse(500);
			client->reading_done(server);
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
			client->reading_done(server);
			return;
		}
		if (processor->read_status == ERROR) {
			client->response.BadResponse(500);
			client->reading_done(server);
			return;
		}	
	}

	if (direction == FROM_CGI && (revents & (POLLERR | POLLNVAL)))
	{
		processor->read_status = ERROR;
		client->response.BadResponse(500);
		client->reading_done(server);
		return;
	}
}

// close the remaining 2 possible pipe-ends when destroying the object
CgiPipe::~CgiPipe()
{
	if (direction == TO_CGI)
		processor->pipe_to_cgi[1] = -1;
	else
		processor->pipe_from_cgi[0] = -1;
}

