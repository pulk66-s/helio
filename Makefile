CC		= g++
SRC		= src/main.cpp
CFLAGS	= -W -Wall -Wextra
OBJ		= $(SRC:.cpp=.o)
NAME	= helio

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(CFLAGS) $(OBJ) -o $(NAME)

fclean: clean
	$(RM) $(NAME)

clean:
	$(RM) $(OBJ)

re: fclean all
