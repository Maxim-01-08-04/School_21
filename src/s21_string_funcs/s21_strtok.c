#include "../s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *new_str;
  char *token;

  if (str != S21_NULL) {
    new_str = str;
  }

  if (new_str == S21_NULL) {
    return S21_NULL;
  }

  while (*new_str && s21_strchr(delim, *new_str)) {
    new_str++;
  }

  if (*new_str == '\0') {
    return S21_NULL;
  }

  token = new_str;

  while (*new_str && !s21_strchr(delim, *new_str)) {
    new_str++;
  }

  if (*new_str) {
    *new_str = '\0';
    new_str++;
  }

  return token;
}
