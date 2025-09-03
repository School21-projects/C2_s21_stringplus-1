#ifndef SRC_S21_STRING_H_
#define SRC_S21_STRING_H_

#include <math.h>
#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define S21_NULL ((void *)0)
#define s21_size_t unsigned long

int s21_sprintf(char *str, const char *format, ...);
void s21_int_to_str(int number, char *str, int *index);
void s21_float_to_str(double value, char *str, int precision);
void s21_oct_to_str(unsigned int number, char *str);
void s21_ptr_to_str(void *ptr, char *str);
void s21_float_to_exp_str(double value, char *str, int precision, int uppercase,
                          int plus_flag);
void s21_gen_to_str(double value, char *str, int precision, int uppercase,
                    int plus_flag, int space_flag);

int s21_sscanf(const char *str, const char *format, ...);

int s21_memcmp(const void *arr1, const void *arr2, s21_size_t num);
int s21_strncmp(const char *str1, const char *str2, s21_size_t n);
char *s21_strerror(int errnum);
char *s21_strchr(const char *str, int ch);
char *s21_strrchr(const char *str, int c);
char *s21_strtok(char *str, const char *delim);
char *s21_strpbrk(const char *str1, const char *str2);
char *s21_strstr(const char *haystack, const char *needle);
char *s21_strncat(char *destination, const char *append, s21_size_t n);
char *s21_strncpy(char *destination, const char *source, s21_size_t n);
void *s21_memset(void *destination, int c, s21_size_t n);
void *s21_memchr(const void *arr, int value, s21_size_t num);
void *s21_memcpy(void *destination, const void *source, s21_size_t n);
s21_size_t s21_strcspn(const char *str, const char *sym);
s21_size_t s21_strlen(const char *str);

void *s21_to_upper(const char *str);
void *s21_to_lower(const char *str);
void *s21_insert(const char *src, const char *str, s21_size_t start_str_i);
void *s21_trim(const char *src, const char *trim_chars);

#endif