with open("text.txt", "w") as file:
	file.write("сюсю мусю")
with open ("text.txt") as file:
	print(file.read())