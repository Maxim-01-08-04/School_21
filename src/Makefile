CC = gcc
CFLAGS = -std=gnu11 -Wall -Wextra -Werror 
COVFLAGS = -fprofile-arcs -ftest-coverage
TESTFLAGS = $(CFLAGS) $(COVFLAGS)

SRC_DIR = s21_string_funcs
SRC_FILES = $(wildcard $(SRC_DIR)/s21_*.c)
OBJ_FILES = $(SRC_FILES:.c=.o)
TEST_FILE = test.c
TARGET = test_string

UNAME = $(shell uname -s)
CHECK_LIBS = -lcheck -lm -lpthread
ifeq ($(UNAME), Linux)
	CHECK_LIBS += -lsubunit -lrt
endif

.PHONY: all test clean gcov_report leaks rebuild

all: s21_string.a

s21_string.a: $(OBJ_FILES)
	ar rcs $@ $^
	ranlib $@

%.o: %.c s21_string.h
	$(CC) $(CFLAGS) -c $< -o $@

test: s21_string.a
	$(CC) $(CFLAGS) $(TEST_FILE) s21_string.a $(CHECK_LIBS) -o $(TARGET)
	./$(TARGET)

gcov_report: clean
	$(CC) $(TESTFLAGS) $(TEST_FILE) $(SRC_FILES) $(CHECK_LIBS) -o $(TARGET)
	./$(TARGET) || true
	lcov -t "$(TARGET)" -o $(TARGET).info -c -d .
	genhtml -o report $(TARGET).info
	rm -f *.gcda *.gcno
	open report/index.html


leaks: test
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes --verbose ./$(TARGET)

clean:
	rm -rf $(TARGET) *.o *.a *.gch *.gcda *.gcno *.info report $(SRC_DIR)/*.o s21_string.a

rebuild: clean all