/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   RequestHandling.hpp                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 14:06:02 by ashadrin          #+#    #+#             */
/*   Updated: 2026/06/28 13:03:56 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once
# include "Response.hpp"
# include <fstream>
# include <cstdio> //for remove()
# include <unistd.h> //for access()

Response handleRequest(Request& req);