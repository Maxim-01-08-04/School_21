#ifndef S21_GREP_H
#define S21_GREP_H

#include <ctype.h>
#include <getopt.h>
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LINE_LENGTH 1024
#define MAX_PATTERNS 100

typedef struct {
  int e;  // Шаблон.
  int i;  // Игнорирует различия регистра.
  int v;  // Инвертирует смысл поиска соответствий.
  int c;  // Выводит только количество совпадающих строк.
  int l;  // Выводит только совпадающие файлы.
  int n;  // Предваряет каждую строку вывода номером строки из файла ввода.
  int h;  // Выводит совпадающие строки, не предваряя их именами файлов.
  int s;  // Подавляет сообщения об ошибках о несуществующих или нечитаемых
          // файлах.
  int f;  // Получает регулярные выражения из файла.
  int o;  // Печатает только совпадающие (непустые) части совпавшей строки.
  char patterns[MAX_PATTERNS][MAX_LINE_LENGTH];
  int pattern_count;
} grep_options;

void parse_options(int argc, char *argv[], grep_options *options);
void process_file(const char *filename, grep_options *options, int argc);
void add_pattern(grep_options *options, const char *pattern);
void read_patterns_from_file(grep_options *options, const char *filename);
void print_match(const char *filename, int line_num, const char *line,
                 grep_options *options, int argc);
void print_count(const char *filename, int count, grep_options *options,
                 int argc);
void print_filename(const char *filename);

#endif