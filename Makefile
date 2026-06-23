webs:
	g++ *.cpp -o web

fclean:
	rm -f web

re: fclean webs
