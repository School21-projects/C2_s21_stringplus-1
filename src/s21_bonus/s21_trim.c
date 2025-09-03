#include "../s21_string.h"

void *s21_trim(const char *src, const char *trim_chars) {
  if (src == S21_NULL) return S21_NULL;

  if (trim_chars == S21_NULL) trim_chars = " \t\n\r\f\v";

  s21_size_t start = 0;
  s21_size_t end = s21_strlen(src);

  while (src[start] && s21_strchr(trim_chars, src[start])) {
    start++;
  }

  while (end > start && s21_strchr(trim_chars, src[end - 1])) {
    end--;
  }

  s21_size_t len = end - start;
  char *str_res = (char *)malloc(len + 1);
  if (str_res) {
    s21_strncpy(str_res, src + start, len);
    str_res[len] = '\0';
  }

  return str_res;
}