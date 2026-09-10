# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: mrazem <mrazem@student.42heilbronn.de>     +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/07/05 10:17:09 by mrazem            #+#    #+#              #
#    Updated: 2026/09/10 23:16:44 by mrazem           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -g -std=c++17

SRCDIR		:= src
SRC			:= \
			test/test_parsing.cpp \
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

# Clean rules
clean:
	@rm -rf $(OBJDIR)

fclean: clean
	@rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
