/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   CgiPipe.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/11 23:19:32 by ashadrin          #+#    #+#             */
/*   Updated: 2026/10/12 00:55:57 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "CgiPipe.hpp"

CgiPipe::CgiPipe(int fd, CgiPipeDirection pipe_direction) : Socket(fd) {
	direction = pipe_direction;
}

void CgiPipe::handle_events(WebServer& server, short revents) {
	if (direction == TO_CGI && (revents & POLLOUT)) {
		processor->parent_writes();
		if (processor->write_status == DONE) {}
		if (processor->write_status == ERROR) {}
	}
	if (direction == FROM_CGI && (revents & (POLLIN | POLLHUP)))
	//POLLHUP - the other side of the pipe has closed its end
		processor->parent_reads();
}