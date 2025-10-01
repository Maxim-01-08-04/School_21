CC = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -pedantic


TARGET = s21_grep

all: $(TARGET)

$(TARGET): s21_grep.o
	$(CC) $(CFLAGS) s21_grep.o -o $(TARGET)

s21_grep.o: s21_grep.c s21_grep.h
	$(CC) $(CFLAGS) -c s21_grep.c -o s21_grep.o

clean:
	rm -rf *.o $(TARGET)

rebuild: clean all

test: $(TARGET)
	./s21_grep_test.sh

.PHONY: all clean rebuild test