#include "../s21_string.h"

char *s21_strchr(const char *str, int ch) {
  char *res = S21_NULL;
  int flag = 0;
  while (*str != '\0' && !flag) {
    if (*str == ch) {
      res = (char *)str;
      flag = 1;
    }
    str++;
  }
  if (ch == '\0') {
    res = (char *)str;
  }
  return res;
}