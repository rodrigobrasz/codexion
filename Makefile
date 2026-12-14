NAME = codexion
CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread -I./include
SRCS = main.c src/coder_init.c src/parse/parse.c \
	src/utils/free.c src/utils/split.c src/utils/utils.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c include/codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re