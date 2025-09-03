#include "../s21_string.h"

char *s21_strtok(char *str, const char *delim) {
  static char *last = S21_NULL;
  char *start = S21_NULL;
  if (str != S21_NULL) {
    last = str;
  }
  if (last == S21_NULL || *last == '\0') {
    return S21_NULL;
  }
  char *curr_ch = last;
  while (*curr_ch != '\0' && s21_strchr(delim, *curr_ch)) {
    ++curr_ch;
  }
  if (*curr_ch == '\0') {
    last = S21_NULL;
    return S21_NULL;
  }
  start = curr_ch;
  while (*curr_ch != '\0' && s21_strchr(delim, *curr_ch) == S21_NULL) {
    ++curr_ch;
  }
  if (*curr_ch != '\0') {
    *curr_ch = '\0';
    last = curr_ch + 1;
  } else {
    last = S21_NULL;
  }
  return start;
}