

CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -g -std=c++17

SRCDIR		:= src
SRC			:= \
			classes/Poll_loop.cpp \
			classes/Response.cpp \
			classes/Socket.cpp \
			parsing/parse_config.cpp \

INCDIRS		:= includes src/classes src/parsing
INCLUDES	:= $(addprefix -I, $(INCDIRS))

NAME		:= poll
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
	@rm -f $(NAME)
	
re: fclean all
.PHONY: all clean fclean re