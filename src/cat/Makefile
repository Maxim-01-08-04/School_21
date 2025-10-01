CC = gcc
CFLAGS = -Wall -Werror -Wextra -std=c11
TARGET = s21_cat
TEST_FILES = test_file.txt test_file2.txt empty.txt binary.bin long_lines.txt

.PHONY: all clean test

all: $(TARGET)

$(TARGET): s21_cat.c
	$(CC) $(CFLAGS) $< -o $@

test: $(TARGET) $(TEST_FILES)
	@echo "Running tests..."
	@bash ./test.sh

test_file.txt:
	@echo -e "Line 1\n\nLine 3\n\tTabbed line\nLine with\vcontrol\fchars" > $@

test_file2.txt:
	@echo -e "Second file\nline" > $@

empty.txt:
	@touch $@

binary.bin:
	@head -c 100 /dev/urandom > $@

long_lines.txt:
	@python3 -c 'print("A" * 1000)' > $@

clean:
	@rm -f $(TARGET) $(TEST_FILES) cat_result.txt expected_result.txt