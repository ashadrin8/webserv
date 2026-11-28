#cookies - small text files or blocks of data helping to track user's activity.
#stored in a cookie jar (browser's cookie storage)
#	examples of cookie attributes: 
# 			Max-Age(how long the cookie lives in seconds (usually 3600 - one hour))
#			Path (which URLs recieve the cookie)
#			Secure (the browser sends this cookie only over HTTPS (with a localhost exception))

#the server sends the cookies that it wants the browser to create or update,
# sets them with a Set-Cookie header, ex:
		# Set-Cookie: sid=abc123; Path=/; HttpOnly; Max-Age=3600
		# Set-Cookie: theme=dark; Path=/
# - can be multiple cookies, information about each stored in a separate header

#the browser send one cookie at a time with a Cookie header, ex.:
		#Cookie: theme=dark; sid=abc123; lang=en
# - letting the server know it's still the same  user

import os

print("Status: 200 OK")
print("Content-Type: text/html")
print()
print("<h1>Hello</h1>")

cookie = os.environ.get("HTTP_COOKIE", "") #get a variable with the name given from the environment
#(if none, return the second parameter)
print(f"your cookie: {cookie}")

pieces = cookie.split("; ") #split according to delimeter

for piece in pieces:
	if "=" in piece:
		name, value = piece.split("=", 1) #split one piece after the given delimeter



#testing for now:
# python3 cookie.py
# HTTP_COOKIE="sid=abc123" python3 cookie.py
# HTTP_COOKIE="theme=dark; sid=abc123" python3 cookie.py
# HTTP_COOKIE="theme=dark" python3 cookie.py