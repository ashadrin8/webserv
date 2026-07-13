/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Routing.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/12 14:26:46 by ashadrin          #+#    #+#             */
/*   Updated: 2026/07/12 17:56:00 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// the router should only answer four questions, in this order. 
// First, which server should handle the request. 
// Second, which location block is the best match, usually by longest prefix. 
// Third, what filesystem path or special route type that implies. 
// Fourth, whether the method is allowed. If the answer is a directory, 
// then the router decides whether there is an index file, whether autoindex 
// is on, or whether it should fail.
#include "Routing.hpp"

Route processRoute(Config config, Request request) {
	Route route;
	

}