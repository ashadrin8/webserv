# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: ashadrin <ashadrin@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/07/05 10:17:09 by mrazem            #+#    #+#              #
#    Updated: 2026/10/12 21:03:07 by ashadrin         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -g -std=c++17

SRCDIR		:= src
SRC			:= main.cpp \
			socket/Socket.cpp \
			socket/ClientSocket.cpp \
			socket/ListeningSocket.cpp \
			socket/WebServer.cpp \
			http/Response.cpp \
			http/HttpException.cpp \
			http/Request.cpp \
			http/RequestHandling.cpp \
			http/MimeTypes.cpp \
			config/Parser.cpp \
			config/ParserServer.cpp \
			config/ParserLocation.cpp \
			routing/Routing.cpp \
			cgi/Cgi.cpp \
			cgi/CgiPipe.cpp \
			utils/utils.cpp


INCDIRS		:= include include/socket include/config include/http include/routing include/cgi include/utils
INCLUDES	:= $(addprefix -I, $(INCDIRS))

NAME		:= webserv
OBJDIR		:= obj
OBJ			:= $(SRC:%.cpp=$(OBJDIR)/%.o)

all: $(NAME)
$(NAME): $(OBJ)
	@$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)
	@echo "Compiled. \nrun with: ./$(NAME)"

$(OBJDIR)/%.o: $(SRCDIR)/%.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(CXXFLAGS) $(INCLUDES) -c $< -o $@

$(OBJDIR):
	@mkdir -p $(OBJDIR)

CGI_SRCS = test/test_cgi/test_cgi.cpp \
			cgi/Cgi.cpp \
			http/Request.cpp \
			http/Response.cpp \
			routing/Routing.cpp \
			http/HttpException.cpp \
            http/MimeTypes.cpp \
            utils/utils.cpp 
CGI_SRCS := $(addprefix $(SRCDIR)/, $(CGI_SRCS))
test-cgi: #if you write words separately, it compiles two times
	c++  $(CGI_SRCS) $(CXXFLAGS) $(INCLUDES) -o test_cgi

# Clean rules
clean:
	@rm -rf $(OBJDIR)

fclean: clean
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
