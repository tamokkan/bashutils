CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11

.PHONY: all clean rebuild

all: s21_cat

s21_cat: s21_cat.c
	$(CC) $(CFLAGS) -o s21_cat s21_cat.c

clean:
	rm -f s21_cat

rebuild:
	$(MAKE) clean
	$(MAKE) all
