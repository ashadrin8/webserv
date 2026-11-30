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
import uuid #universally unique identifier


cookie = os.environ.get("HTTP_COOKIE", "") #get a variable with the name given from the environment
#(if none, return the second parameter)
# print(f"your cookie: {cookie}")

new_visitor = False
sid_valid = False
greeting = "welcome back!"

pieces = cookie.split("; ") #split according to delimeter
sid = "none" #session id
choice = ""

for piece in pieces:
	if "=" in piece:
		name, value = piece.split("=", 1) #split one piece after the given delimeter
		if name == "sid":
			sid = value
			sid_valid = True
			if len(sid) != 32:
				sid_valid = False
			for ch in sid:
				if ch not in "0123456789abcdef":
					sid_valid = False
			

if sid == "none" or sid_valid == False:
	new_visitor = True
	sid = uuid.uuid4().hex
	greeting = "hi! looks like you're new around here"

os.makedirs("sessions", exist_ok=True) #creates a folder, no conflicts if it already exists
path = os.path.join("sessions", sid + ".txt") #puts / itself instead of ,

visits = 1
if os.path.exists(path):
	with open(path) as file:
		lines = file.readlines()
		for line in lines:
			if line.startswith("visits="):
				visits = (int(line[7:].strip() or 0)) + 1 #0 - protection against failure
			if line.startswith("choice="):
				choice = line[7:].strip()

with open(path, "w") as file:
	file.write("visits=" + str(visits) + "\n")
	file.write("choice=" + choice + "\n")


# print(f"Your sid: {sid}")
# print()

print("Status: 200 OK")
print("Content-Type: text/html")
if (new_visitor):
	print(f"Set-Cookie: sid={sid}; Path=/; HttpOnly; Max-Age=3600")
print()
print(f"<h1>choice #{visits}</h1>")
print(greeting)
# print(f"you've visited us {visits} times")


#testing for now:
# python3 cookie.py
# HTTP_COOKIE="sid=abc123" python3 cookie.py
# HTTP_COOKIE="theme=dark; sid=abc123" python3 cookie.py
# HTTP_COOKIE="theme=dark" python3 cookie.py