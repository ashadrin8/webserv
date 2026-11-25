process Route:

pick config

if(method not allowed)
	return error 405;

if(redirect)
	return redirectRoute

if(CGI)
	type = CGI
	return route;


PATH stuff
1. if( not a valid path)
	return error 404

2. if (is a directory?)
{
	if (has index file?)
		type = STATIC FILE
		return route;

	if autoindexenabled
		type = DIRECTORY_LISTING;
		return route 

	return error 403
}

3. if (is a regular file)
	type = STATIC_FILE;
	return route;

return error (404)


