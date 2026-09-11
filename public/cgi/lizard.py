# we're just printing here. it needs to print 
# cgi headers, then one empty line, then a body

print("Content-Type: text/html") #for proper structure we would  end="\r\n"
print() #and here as well
print("<html><body><h1>no pictures because it was temporarily invaded by lizards</h1></body></html>")