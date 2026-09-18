/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MimeTypes.hpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:51:47 by ashadrin          #+#    #+#             */
/*   Updated: 2026/06/23 10:55:56 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// MIME - Multipurpose Internet Mail Extension
//  consists of a type and subtype, separated by a forward slash
#pragma once
# include <map>
# include <string>

std::string getMimeType(std::string extension);
std::string getExtension(std::string mime_type);
