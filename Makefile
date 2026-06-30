NAME = webs

CXX = g++
CXXFLAGS = -Iinclude

SRCS = src/*.cpp


all: $(NAME)

$(NAME):
	$(CXX) $(CXXFLAGS) $(SRCS) -o web

fclean:
	rm -f web

re: fclean $(NAME)
