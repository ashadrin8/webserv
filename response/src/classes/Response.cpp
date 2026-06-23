/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Response.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 11:46:56 by mrazem            #+#    #+#             */
/*   Updated: 2026/06/23 11:46:57 by mrazem           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Response.hpp"
#include <sstream>

std::string Response::buildMeABuffer() const
{
    std::ostringstream oss;

    oss << version << " " << status << " " << reason << "\r\n";

    for (std::map<std::string, std::string>::const_iterator it = headers.begin(); it!= headers.end(); it++)
    {
        oss << it->first << ": " << it->second << "\r\n";
    }
    oss << "\r\n";
    oss << body;

    return oss.str();
}