/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   MimeTypes.cpp                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/06/23 10:51:36 by ashadrin          #+#    #+#             */
/*   Updated: 2026/06/23 10:56:06 by ashadrin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "MimeTypes.hpp"

//static - not visible outside the file
static const std::map<std::string, std::string> mimes = {
	{".html", "text/html"},
	{".css", "text/css"},
	{".js", "application/javascript"},
	{".json", "application/json"},
	{".jpg", "image/jpeg"},
	{".jpeg", "image/jpeg"},
	{".png", "image/png"},
	{".gif", "image/gif"},
	{".ico", "image/x-icon"},
	{".mp3", "audio/mpeg"},
	{".mp4", "video/mp4"},
	{".pdf", "application/pdf"},
	{".txt", "text/plain"}
};

std::string getMimeType(std::string extension) {
	auto it = mimes.find(extension);
	if (it == mimes.end())
		//default binary mime type - just treating it as raw binary data
		return "application/octet-stream";
	return it->second;
}

std::string getExtension(std::string mime_type) {
	for (auto it = mimes.begin(); it != mimes.end(); ++it) {
		if (it->second == mime_type)
			return it->first;
	}
	return ".txt";
	//.bin - arbitrary binary data
	//.dat - unknown data type
}