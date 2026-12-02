NAME = identify

CXX = c++
INCLUDE = -I includes
FLAGS = -Wall -Wextra -Werror -fsanitize=address -std=c++98 $(INCLUDE)


SRC =	A.cpp \
		B.cpp \
		C.cpp \
		Base.cpp \
		main.cpp

OBJDIR = obj
OBJ = $(SRC:%.cpp=$(OBJDIR)/%.o)

$(NAME) : $(OBJ)
	@$(CXX) $(FLAGS) $(OBJ) -o $@

$(OBJDIR)/%.o: %.cpp
	@mkdir -p $(dir $@)
	@$(CXX) $(FLAGS) -c $< -o $@
	@$(call show_progress, $<)

all : $(NAME)

clean:
	@rm -rf $(OBJ) $(OBJDIR)

fclean: clean
	@rm -rf $(NAME)

re: fclean all

.PHONY: fclean clean re all
