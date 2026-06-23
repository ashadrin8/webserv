/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.hpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 11:46:53 by mrazem            #+#    #+#             */
/*   Updated: 2026/06/23 11:46:54 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RESPONSE_HPP
#define RESPONSE_HPP

#include <map>
#include <iostream>


class Response
{
	public:
		std::string version;
		int status;
		std::string reason;
		std::map<std::string, std::string> headers;
		std::string body;

		std::string buildMeABuffer() const;
};

#endif