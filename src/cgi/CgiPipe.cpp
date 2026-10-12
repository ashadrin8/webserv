/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CgiPipe.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 23:19:32 by ashadrin          #+#    #+#             */
/*   Updated: 2026/10/12 19:09:13 by ashadrin         ###   ########.fr       */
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

void CgiPipe::handle_events(WebServer& server, short revents) {
	(void)server;
	if (direction == TO_CGI && (revents & POLLOUT)) {
		processor->parent_writes();
		if (processor->write_status == DONE) {}
		if (processor->write_status == ERROR)
			return;
	}
	if (direction == FROM_CGI && (revents & (POLLIN | POLLHUP))) {
	//POLLHUP - the other side of the pipe has closed its end
		processor->parent_reads();
		if (processor->read_status == DONE) {
			processor->process_output(processor->output);
		}
		if (processor->read_status == ERROR) {}	
	}
}