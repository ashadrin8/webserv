

CXX			:= c++
CXXFLAGS	:= -Wall -Wextra -Werror -g -std=c++17

SRC			:= poll_main.cpp Response.cpp print_utils.cpp client_utils.cpp
NAME		:= poll
OBJDIR		:= obj
OBJ			:= $(SRC:%.cpp=$(OBJDIR)/%.o)


all: $(NAME)
$(NAME): $(OBJ)
	@$(CXX) $(CXXFLAGS) $(OBJ) -o $(NAME)
	@echo "Compiled. \nrun with: ./$(NAME)"

$(OBJDIR)/%.o: %.cpp | $(OBJDIR)
	@$(CXX) $(CXXFLAGS) -c $< -o $@

$(OBJDIR):
	@mkdir -p $(OBJDIR)

# Clean rules
clean:
	@rm -rf $(OBJDIR)

fclean: clean
	@rm -f $(NAME)
	
re: fclean all
.PHONY: all clean fclean re