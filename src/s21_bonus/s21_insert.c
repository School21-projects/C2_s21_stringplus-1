#include "../s21_string.h"

void *s21_insert(const char *src, const char *str, s21_size_t start_str_i) {
  char *str_res = S21_NULL;

  if (src != S21_NULL && str != S21_NULL) {
    s21_size_t strlen_src = s21_strlen(src);
    s21_size_t strlen_str = s21_strlen(str);

    if (start_str_i > strlen_src) {
      return S21_NULL;
    }

    str_res = malloc(strlen_src + strlen_str + 1);
    if (str_res != S21_NULL) {
      s21_size_t curr_index = 0;

      for (; curr_index < start_str_i; curr_index++) {
        str_res[curr_index] = src[curr_index];
      }

      for (s21_size_t index_str = 0; index_str < strlen_str;
           index_str++, curr_index++) {
        str_res[curr_index] = str[index_str];
      }

      for (s21_size_t index_src = start_str_i; index_src <= strlen_src;
           index_src++, curr_index++) {
        str_res[curr_index] = src[index_src];
      }
    }
  }

  return str_res;
}