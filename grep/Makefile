CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

.PHONY: all clean rebuild

all: s21_grep

s21_grep: s21_grep.c
	$(CC) $(CFLAGS) -o s21_grep s21_grep.c

clean:
	rm -f s21_grep

rebuild:
	$(MAKE) clean
	$(MAKE) all