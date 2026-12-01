CC ?= gcc
CFLAGS ?= -std=c99 -Wall -Wextra -Werror

test: test_game_logic
	./test_game_logic

test_game_logic: test_game_logic.c ../include/game_logic.h
	$(CC) $(CFLAGS) -o $@ test_game_logic.c

clean:
	rm -f test_game_logic

.PHONY: test clean
