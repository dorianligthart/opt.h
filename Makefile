NAME  := option_test
CC    := clang
CLAGS := -g -Wall -Wextra #-Wno-unused-parameter
SRC   := main.c

re: all
	rm tags && make tags
tags:
	ctags -R *\.[hc]

all: $(SRC)
	$(CC) $(CFLAGS) -o $(NAME) $(SRC)
