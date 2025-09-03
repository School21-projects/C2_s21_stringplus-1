#include <float.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>

#include "../s21_string.h"
#include "string_suite.h"

START_TEST(test_s21_memchr) {
  char str[] = "Hello, world!";
  ck_assert_ptr_eq(s21_memchr(str, 'w', strlen(str)),
                   memchr(str, 'w', strlen(str)));
  ck_assert_ptr_eq(s21_memchr(str, 'z', strlen(str)),
                   memchr(str, 'z', strlen(str)));
  ck_assert_ptr_eq(s21_memchr(str, 'o', 5), memchr(str, 'o', 5));
  ck_assert_ptr_eq(s21_memchr(str, '\0', strlen(str) + 1),
                   memchr(str, '\0', strlen(str) + 1));
  ck_assert_ptr_eq(s21_memchr(str, 'H', strlen(str)),
                   memchr(str, 'H', strlen(str)));
}
END_TEST

START_TEST(test_s21_memcmp) {
  char str1[] = "Hello, world!";
  char str2[] = "Hello, world!";
  ck_assert_int_eq(s21_memcmp(str1, str2, strlen(str1)),
                   memcmp(str1, str2, strlen(str1)));

  char str3[] = "Hello, World!";
  ck_assert_int_eq(s21_memcmp(str1, str3, strlen(str1)),
                   memcmp(str1, str3, strlen(str1)));

  ck_assert_int_eq(s21_memcmp(str1, str3, 6), memcmp(str1, str3, 6));
  ck_assert_int_eq(s21_memcmp(str1, str3, 0), memcmp(str1, str3, 0));

  char str5[20] = "Hello!";
  char str6[20] = "Hello World";
  ck_assert_int_eq(s21_memcmp(str5, str6, 6), memcmp(str5, str6, 6));
  ck_assert_int_eq(s21_memcmp(str5, str6, 3), memcmp(str5, str6, 3));
  ck_assert_int_eq(s21_memcmp(str5, str6, 15), memcmp(str5, str6, 15));
}
END_TEST

START_TEST(test_s21_memcpy) {
  char dest[20];
  char src[] = "Hello, world!";
  ck_assert_ptr_eq(s21_memcpy(dest, src, strlen(src) + 1),
                   memcpy(dest, src, strlen(src) + 1));
  ck_assert_str_eq(dest, src);

  char src2[] = "Test string";
  ck_assert_ptr_eq(s21_memcpy(dest, src2, strlen(src2) + 1),
                   memcpy(dest, src2, strlen(src2) + 1));
  ck_assert_str_eq(dest, src2);

  char src3[] = "12345";
  ck_assert_ptr_eq(s21_memcpy(dest, src3, strlen(src3) + 1),
                   memcpy(dest, src3, strlen(src3) + 1));
  ck_assert_str_eq(dest, src3);
}
END_TEST

START_TEST(test_s21_memset) {
  char str[20] = "Hello, world!";
  ck_assert_ptr_eq(s21_memset(str, 'a', 5), memset(str, 'a', 5));
  ck_assert_str_eq(str, "aaaaa, world!");

  char str2[20] = "Hello, world!";
  ck_assert_ptr_eq(s21_memset(str2, '\0', 5), memset(str2, '\0', 5));
  ck_assert_str_eq(str2 + 5, ", world!");

  char str3[20] = "Hello, world!";
  ck_assert_ptr_eq(s21_memset(str3, 'x', 10), memset(str3, 'x', 10));
  ck_assert_str_eq(str3, "xxxxxxxxxxld!");
}
END_TEST

START_TEST(test_s21_strncat) {
  char dest[20] = "Hello";
  char src[] = ", world!";
  ck_assert_str_eq(s21_strncat(dest, src, 8), strncat(dest, src, 8));

  char dest2[20] = "Hi";
  char src2[] = ", everyone!";
  ck_assert_str_eq(s21_strncat(dest2, src2, 5), strncat(dest2, src2, 5));

  char dest3[20] = "Test";
  ck_assert_str_eq(s21_strncat(dest3, "", 5), strncat(dest3, "", 5));

  char dest4[20] = "Good";
  char src3[] = " morning!";
  ck_assert_str_eq(s21_strncat(dest4, src3, 20), strncat(dest4, src3, 20));
}
END_TEST

START_TEST(test_s21_strchr) {
  char str[] = "Hello, world!";
  ck_assert_ptr_eq(s21_strchr(str, 'w'), strchr(str, 'w'));
  ck_assert_ptr_eq(s21_strchr(str, 'z'), strchr(str, 'z'));
  ck_assert_ptr_eq(s21_strchr(str, 'o'), strchr(str, 'o'));
  ck_assert_ptr_eq(s21_strchr(str, '\0'), strchr(str, '\0'));
  ck_assert_ptr_eq(s21_strchr(str, 'H'), strchr(str, 'H'));
  ck_assert_ptr_eq(s21_strchr(str, 'l'), strchr(str, 'l'));
}
END_TEST

START_TEST(test_s21_strncmp) {
  char str1[] = "Hello, world!";
  char str2[] = "Hello, world!";
  ck_assert_int_eq(s21_strncmp(str1, str2, strlen(str1)),
                   strncmp(str1, str2, strlen(str1)));
  char str3[] = "Hello, World!";
  ck_assert_int_eq(s21_strncmp(str1, str3, 6), strncmp(str1, str3, 6));
  ck_assert_int_eq(s21_strncmp(str1, str3, 0), strncmp(str1, str3, 0));
  char str4[] = "Hello!";
  char str5[] = "Hello World";
  ck_assert_int_eq(s21_strncmp(str4, str5, 6), strncmp(str4, str5, 6));
  ck_assert_int_eq(s21_strncmp(str4, str5, 3), strncmp(str4, str5, 3));
}
END_TEST

START_TEST(test_s21_strncpy) {
  char dest[20];
  char src[] = "Hello, world!";
  ck_assert_str_eq(s21_strncpy(dest, src, strlen(src) + 1),
                   strncpy(dest, src, strlen(src) + 1));
  ck_assert_str_eq(dest, src);

  char src2[] = "Test string";
  ck_assert_str_eq(s21_strncpy(dest, src2, strlen(src2) + 1),
                   strncpy(dest, src2, strlen(src2) + 1));
  ck_assert_str_eq(dest, src2);

  char src4[] = "Short";
  s21_strncpy(dest, src4, 10);
  ck_assert_str_eq(dest, src4);
  ck_assert_int_eq(dest[6], '\0');
  ck_assert_int_eq(dest[7], '\0');
  ck_assert_int_eq(dest[8], '\0');
  ck_assert_int_eq(dest[9], '\0');
}
END_TEST

START_TEST(test_s21_strcspn) {
  char str1[] = "Hello, world!";
  char str2[] = "aeiou";
  ck_assert_int_eq(s21_strcspn(str1, str2), strcspn(str1, str2));

  char str3[] = "Hello, world!";
  char str4[] = "xyz";
  ck_assert_int_eq(s21_strcspn(str3, str4), strcspn(str3, str4));

  char str5[] = "12345";
  char str6[] = "67890";
  ck_assert_int_eq(s21_strcspn(str5, str6), strcspn(str5, str6));

  char str7[] = "Hello";
  char str8[] = "";
  ck_assert_int_eq(s21_strcspn(str7, str8), strcspn(str7, str8));
}
END_TEST

START_TEST(test_s21_strerror) {
  ck_assert_str_eq(s21_strerror(0), strerror(0));
  ck_assert_str_eq(s21_strerror(ENOENT), strerror(ENOENT));
  ck_assert_str_eq(s21_strerror(EINVAL), strerror(EINVAL));
  ck_assert_str_eq(s21_strerror(-2), "Unknown error -2");
  ck_assert_str_eq(s21_strerror(135), "Unknown error 135");
  ck_assert_str_eq(s21_strerror(-1), "Unknown error -1");
  ck_assert_str_eq(s21_strerror(134), strerror(134));
}
END_TEST

START_TEST(test_s21_strlen) {
  ck_assert_int_eq(s21_strlen("Hello, world!"), strlen("Hello, world!"));
  ck_assert_int_eq(s21_strlen(""), strlen(""));
  ck_assert_int_eq(s21_strlen("Test string"), strlen("Test string"));
  ck_assert_int_eq(s21_strlen("Another test string"),
                   strlen("Another test string"));
}
END_TEST

START_TEST(test_s21_strpbrk) {
  char str1[] = "Hello, world!";
  char str2[] = "aeiou";
  ck_assert_ptr_eq(s21_strpbrk(str1, str2), strpbrk(str1, str2));

  char str3[] = "Hello, world!";
  char str4[] = "xyz";
  ck_assert_ptr_eq(s21_strpbrk(str3, str4), strpbrk(str3, str4));

  char str5[] = "12345";
  char str6[] = "67890";
  ck_assert_ptr_eq(s21_strpbrk(str5, str6), strpbrk(str5, str6));

  char str7[] = "Hello";
  char str8[] = "";
  ck_assert_ptr_eq(s21_strpbrk(str7, str8), strpbrk(str7, str8));
}
END_TEST

START_TEST(test_s21_strrchr) {
  char str[] = "Hello, world!";
  ck_assert_ptr_eq(s21_strrchr(str, 'o'), strrchr(str, 'o'));
  ck_assert_ptr_eq(s21_strrchr(str, 'z'), strrchr(str, 'z'));
  ck_assert_ptr_eq(s21_strrchr(str, 'H'), strrchr(str, 'H'));
  ck_assert_ptr_eq(s21_strrchr(str, 'l'), strrchr(str, 'l'));
  ck_assert_ptr_eq(s21_strrchr(str, '\0'), strrchr(str, '\0'));
}
END_TEST

START_TEST(test_s21_strstr) {
  char haystack[] = "Hello, world!";
  char needle[] = "world";
  ck_assert_ptr_eq(s21_strstr(haystack, needle), strstr(haystack, needle));

  char needle2[] = "planet";
  ck_assert_ptr_eq(s21_strstr(haystack, needle2), strstr(haystack, needle2));

  char needle3[] = "";
  ck_assert_ptr_eq(s21_strstr(haystack, needle3), strstr(haystack, needle3));

  char haystack2[] = "Another test string";
  char needle4[] = "test";
  ck_assert_ptr_eq(s21_strstr(haystack2, needle4), strstr(haystack2, needle4));
}
END_TEST

START_TEST(test_s21_strtok) {
  char str[] = "Hello, world! How are you?";
  char delim[] = " ";
  char *token1 = s21_strtok(str, delim);
  char *token2 = strtok(str, delim);
  while (token1 && token2) {
    ck_assert_str_eq(token1, token2);
    token1 = s21_strtok(NULL, delim);
    token2 = strtok(NULL, delim);
  }

  char str2[] = "Another test,string;for,tokenization";
  char delim2[] = ",;";
  char *token3 = s21_strtok(str2, delim2);
  char *token4 = strtok(str2, delim2);
  while (token3 && token4) {
    ck_assert_str_eq(token3, token4);
    token3 = s21_strtok(NULL, delim2);
    token4 = strtok(NULL, delim2);
  }
}
END_TEST

START_TEST(test_s21_strtok_empty_string) {
  char str[] = "";
  char delim[] = " ,!";
  char *token;

  token = s21_strtok(str, delim);
  ck_assert_ptr_eq(token, NULL);
}
END_TEST

START_TEST(test_s21_strtok_only_delimiters) {
  char str[] = ";;;;";
  char delim[] = ";";
  char *token;

  token = s21_strtok(str, delim);
  ck_assert_ptr_eq(token, NULL);
}
END_TEST

START_TEST(test_s21_strtok_no_delimiters) {
  char str[] = "HelloWorld";
  char delim[] = " ,!";
  char *token;

  token = s21_strtok(str, delim);
  ck_assert_str_eq(token, "HelloWorld");

  token = s21_strtok(NULL, delim);
  ck_assert_ptr_eq(token, NULL);
}
END_TEST

START_TEST(test_s21_strtok_multiple_delimiters) {
  char str[] = "Hello;;world;;this;;is;;a;;test";
  char delim[] = ";";
  char *token;

  token = s21_strtok(str, delim);
  ck_assert_str_eq(token, "Hello");

  token = s21_strtok(NULL, delim);
  ck_assert_str_eq(token, "world");

  token = s21_strtok(NULL, delim);
  ck_assert_str_eq(token, "this");

  token = s21_strtok(NULL, delim);
  ck_assert_str_eq(token, "is");

  token = s21_strtok(NULL, delim);
  ck_assert_str_eq(token, "a");

  token = s21_strtok(NULL, delim);
  ck_assert_str_eq(token, "test");

  token = s21_strtok(NULL, delim);
  ck_assert_ptr_eq(token, NULL);
}
END_TEST

START_TEST(test_handle_int) {
  char buffer1[100];
  char buffer2[100];
  int value = 42;

  s21_sprintf(buffer1, "Integer: %d", value);
  sprintf(buffer2, "Integer: %d", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with width: %5d", value);
  sprintf(buffer2, "Integer with width: %5d", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with zero padding: %05d", value);
  sprintf(buffer2, "Integer with zero padding: %05d", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with sign: %+d", value);
  sprintf(buffer2, "Integer with sign: %+d", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with space: % d", value);
  sprintf(buffer2, "Integer with space: % d", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with negative width: %-5d", value);
  sprintf(buffer2, "Integer with negative width: %-5d", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with large number: %d", INT_MAX);
  sprintf(buffer2, "Integer with large number: %d", INT_MAX);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with negative number: %d", -42);
  sprintf(buffer2, "Integer with negative number: %d", -42);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_float) {
  char buffer1[100];
  char buffer2[100];
  double value = 3.14159;

  s21_sprintf(buffer1, "Float: %f", value);
  sprintf(buffer2, "Float: %f", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with width: %10f", value);
  sprintf(buffer2, "Float with width: %10f", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with width and zero padding: %010f", value);
  sprintf(buffer2, "Float with width and zero padding: %010f", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with precision: %.2f", value);
  sprintf(buffer2, "Float with precision: %.2f", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with width and precision: %10.2f", value);
  sprintf(buffer2, "Float with width and precision: %10.2f", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with negative width: %-10.2f", value);
  sprintf(buffer2, "Float with negative width: %-10.2f", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float small: %f", 0.00001);
  sprintf(buffer2, "Float small: %f", 0.00001);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float big: %.10f", 3.141592653589793);
  sprintf(buffer2, "Float big: %.10f", 3.141592653589793);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_exp) {
  char buffer1[100];
  char buffer2[100];
  double value = 7452895.258;

  s21_sprintf(buffer1, "Scientific: %e", value);
  sprintf(buffer2, "Scientific: %e", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with width: %10e", value);
  sprintf(buffer2, "Scientific with width: %10e", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with width and zero padding: %010e", value);
  sprintf(buffer2, "Scientific with width and zero padding: %010e", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with precision: %.2e", value);
  sprintf(buffer2, "Scientific with precision: %.2e", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with width and precision: %10.2e", value);
  sprintf(buffer2, "Scientific with width and precision: %10.2e", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with negative width: %-10.2e", value);
  sprintf(buffer2, "Scientific with negative width: %-10.2e", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_gen) {
  char buffer1[100];
  char buffer2[100];
  double value = 31418978.674;

  s21_sprintf(buffer1, "General: %g", value);
  sprintf(buffer2, "General: %g", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with width: %10g", value);
  sprintf(buffer2, "General with width: %10g", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with precision: %.2g", value);
  sprintf(buffer2, "General with precision: %.2g", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with width and precision: %10.2g", value);
  sprintf(buffer2, "General with width and precision: %10.2g", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with negative width: %-10.2g", value);
  sprintf(buffer2, "General with negative width: %-10.2g", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with width and zero padding: %010g", value);
  sprintf(buffer2, "General with width and zero padding: %010g", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_hex) {
  char buffer1[100];
  char buffer2[100];
  unsigned int value = 255;

  s21_sprintf(buffer1, "Hex: %x", value);
  sprintf(buffer2, "Hex: %x", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with width: %8x", value);
  sprintf(buffer2, "Hex with width: %8x", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with width and zero padding: %08x", value);
  sprintf(buffer2, "Hex with width and zero padding: %08x", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with `0x` prefix: %#x", value);
  sprintf(buffer2, "Hex with `0x` prefix: %#x", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with negative width: %-8x", value);
  sprintf(buffer2, "Hex with negative width: %-8x", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with upper case: %X", value);
  sprintf(buffer2, "Hex with upper case: %X", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with `0x` prefix and upper case: %#X", value);
  sprintf(buffer2, "Hex with `0x` prefix and upper case: %#X", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_char) {
  char buffer1[100];
  char buffer2[100];
  char value = 'A';

  s21_sprintf(buffer1, "Char: %c", value);
  sprintf(buffer2, "Char: %c", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Char with width: %5c", value);
  sprintf(buffer2, "Char with width: %5c", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Char with negative width: %-5c", value);
  sprintf(buffer2, "Char with negative width: %-5c", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_str) {
  char buffer1[100];
  char buffer2[100];
  char *value = "Hello, world!";

  s21_sprintf(buffer1, "String: %s", value);
  sprintf(buffer2, "String: %s", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "String with width: %20s", value);
  sprintf(buffer2, "String with width: %20s", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "String with width and padding: %20s", "Hello");
  sprintf(buffer2, "String with width and padding: %20s", "Hello");
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "String with negative width: %-20s", "Hello");
  sprintf(buffer2, "String with negative width: %-20s", "Hello");
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "String with precision: %.5s", value);
  sprintf(buffer2, "String with precision: %.5s", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "String with width and precision: %10.5s", value);
  sprintf(buffer2, "String with width and precision: %10.5s", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_oct) {
  char buffer1[100];
  char buffer2[100];
  unsigned int value = 255;

  s21_sprintf(buffer1, "Octal: %o", value);
  sprintf(buffer2, "Octal: %o", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Octal with width: %8o", value);
  sprintf(buffer2, "Octal with width: %8o", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Octal with zero padding: %08o", value);
  sprintf(buffer2, "Octal with zero padding: %08o", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Octal with hash: %#o", value);
  sprintf(buffer2, "Octal with hash: %#o", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Octal with negative width: %-8o", value);
  sprintf(buffer2, "Octal with negative width: %-8o", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_pointer) {
  char buffer1[100];
  char buffer2[100];
  void *value = (void *)0x1234abcd;

  s21_sprintf(buffer1, "Pointer: %p", value);
  sprintf(buffer2, "Pointer: %p", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Pointer with width: %20p", value);
  sprintf(buffer2, "Pointer with width: %20p", value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Pointer with negative width: %-20p", value);
  sprintf(buffer2, "Pointer with negative width: %-20p", value);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_flags_and_width) {
  char buffer1[100];
  char buffer2[100];
  s21_sprintf(buffer1, "Integer with plus: %+d", 42);
  sprintf(buffer2, "Integer with plus: %+d", 42);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with space: % d", 42);
  sprintf(buffer2, "Integer with space: % d", 42);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with zero padding: %05d", 42);
  sprintf(buffer2, "Integer with zero padding: %05d", 42);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with hash: %#x", 255);
  sprintf(buffer2, "Integer with hash: %#x", 255);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Integer with minus: %-5d", 42);
  sprintf(buffer2, "Integer with minus: %-5d", 42);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with plus: %+f", 3.14);
  sprintf(buffer2, "Float with plus: %+f", 3.14);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with space: % f", 3.14);
  sprintf(buffer2, "Float with space: % f", 3.14);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Float with zero padding: %010f", 3.14);
  sprintf(buffer2, "Float with zero padding: %010f", 3.14);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with plus: %+e", 314159.26);
  sprintf(buffer2, "Scientific with plus: %+e", 314159.26);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Scientific with space: % e", 314159.51);
  sprintf(buffer2, "Scientific with space: % e", 314159.51);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with plus: %+g", 314159.26);
  sprintf(buffer2, "General with plus: %+g", 314159.26);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "General with space: % g", 314159.51);
  sprintf(buffer2, "General with space: % g", 314159.51);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with hash: %#x", 255);
  sprintf(buffer2, "Hex with hash: %#x", 255);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Hex with upper case and hash: %#X", 255);
  sprintf(buffer2, "Hex with upper case and hash: %#X", 255);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_edge_cases) {
  char buffer1[100];
  char buffer2[100];
  s21_sprintf(buffer1, "Edge case min int: %d", INT_MIN);
  sprintf(buffer2, "Edge case min int: %d", INT_MIN);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Edge case max int: %d", INT_MAX);
  sprintf(buffer2, "Edge case max int: %d", INT_MAX);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Edge case large scientific: %.2e", 1.7e+308);
  sprintf(buffer2, "Edge case large scientific: %.2e", 1.7e+308);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_handle_unsigned) {
  char buffer1[100];
  char buffer2[100];
  unsigned int u_value = 42;

  s21_sprintf(buffer1, "Unsigned: %u", u_value);
  sprintf(buffer2, "Unsigned: %u", u_value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Unsigned with width: %5u", u_value);
  sprintf(buffer2, "Unsigned with width: %5u", u_value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Unsigned with zero padding: %05u", u_value);
  sprintf(buffer2, "Unsigned with zero padding: %05u", u_value);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Unsigned long: %lu", (unsigned long)1234567890);
  sprintf(buffer2, "Unsigned long: %lu", (unsigned long)1234567890);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Unsigned short: %hu", (unsigned short)65000);
  sprintf(buffer2, "Unsigned short: %hu", (unsigned short)65000);
  ck_assert_str_eq(buffer1, buffer2);

  s21_sprintf(buffer1, "Unsigned with large value: %u", UINT_MAX);
  sprintf(buffer2, "Unsigned with large value: %u", UINT_MAX);
  ck_assert_str_eq(buffer1, buffer2);
}
END_TEST

START_TEST(test_sscanf_int) {
  int x, y;
  int result = s21_sscanf("123 456", "%d %d", &x, &y);
  ck_assert_int_eq(result, 2);
  ck_assert_int_eq(x, 123);
  ck_assert_int_eq(y, 456);
}
END_TEST

START_TEST(test_sscanf_float) {
  float x, y;
  int result = s21_sscanf("3.14 -1.23", "%f %f", &x, &y);
  ck_assert_int_eq(result, 2);
  ck_assert_float_eq_tol(x, 3.14, 0.01);
  ck_assert_float_eq_tol(y, -1.23, 0.01);
}
END_TEST

START_TEST(test_sscanf_string) {
  char x[20], y[20];
  int result = s21_sscanf("hello world", "%s %s", x, y);
  ck_assert_int_eq(result, 2);
  ck_assert_str_eq(x, "hello");
  ck_assert_str_eq(y, "world");
}
END_TEST

START_TEST(test_sscanf_negative_int) {
  int x;
  int result = s21_sscanf("-123", "%d", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_int_eq(x, -123);
}
END_TEST

START_TEST(test_sscanf_skip_whitespaces) {
  char x[20];
  int result = s21_sscanf(" abc ", "%s", x);
  ck_assert_int_eq(result, 1);
  ck_assert_str_eq(x, "abc");
}
END_TEST

START_TEST(test_sscanf_mixed_type) {
  int x;
  float y;
  char z[20];
  int result = s21_sscanf("123 4.56 hello", "%d %f %s", &x, &y, z);
  ck_assert_int_eq(result, 3);
  ck_assert_int_eq(x, 123);
  ck_assert_float_eq_tol(y, 4.56, 0.01);
  ck_assert_str_eq(z, "hello");
}
END_TEST

START_TEST(test_sscanf_width_specifier) {
  char x[20], y[20];
  int result = s21_sscanf("hello world", "%5s %5s", x, y);
  ck_assert_int_eq(result, 2);
  ck_assert_str_eq(x, "hello");
  ck_assert_str_eq(y, "world");
}
END_TEST

START_TEST(test_sscanf_n_assignment) {
  int x, y;
  int result = s21_sscanf("123 456", "%d%n %d", &x, &y, &y);
  ck_assert_int_eq(result, 2);
  ck_assert_int_eq(x, 123);
  ck_assert_int_eq(y, 456);
}
END_TEST

START_TEST(s21_sscanf_test_17_o_option) {
  uint32_t a1, a2;
  const char str[] = "          \n             \n     5";
  const char fstr[] = "%o";
  uint32_t res1 = s21_sscanf(str, fstr, &a1);
  uint32_t res2 = sscanf(str, fstr, &a2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
}

END_TEST

START_TEST(s21_sscanf_test_18_o_option) {
  uint16_t a1, a2;
  const char str[] = "12";
  const char fstr[] = "%ho";
  uint16_t res1 = s21_sscanf(str, fstr, &a1);
  uint16_t res2 = sscanf(str, fstr, &a2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
}
END_TEST

START_TEST(test_sscanf_spec_i_int1) {
  long long a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0;
  const char str[] = "100 500 -600 +700";
  const char fstr[] = "%lli %lli %lli %lli";

  int16_t res1 = s21_sscanf(str, fstr, &a1, &b1, &c1, &d1);
  int16_t res2 = sscanf(str, fstr, &a2, &b2, &c2, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_spec_i_int2) {
  long long a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0;
  const char str[] = "100500-600+700 123";
  const char fstr[] = "%lli %lld %lld %lli";

  int16_t res1 = s21_sscanf(str, fstr, &a1, &b1, &c1, &d1);
  int16_t res2 = sscanf(str, fstr, &a2, &b2, &c2, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_hex) {
  long long a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0;
  const char str[] = " 63DD 0xf 0xf 0xf5555555 ddd   4    3    1 ";
  const char fstr[] = "%lli %lld %lld %lli";

  int16_t res1 = s21_sscanf(str, fstr, &a1, &b1, &c1, &d1);
  int16_t res2 = sscanf(str, fstr, &a2, &b2, &c2, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(d1, d2);
}
END_TEST

START_TEST(test_sscanf_pointer) {
  void *x;
  int result = s21_sscanf("0x7fff5fbff8b0", "%p", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_ptr_ne(x, NULL);
}
END_TEST

START_TEST(test_sscanf_char) {
  char x;
  int result = s21_sscanf("a", "%c", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_int_eq(x, 'a');
}
END_TEST

START_TEST(test_sscanf_negative_float) {
  float x;
  int result = s21_sscanf("-3.14", "%f", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_float_eq_tol(x, -3.14, 0.01);
}
END_TEST

START_TEST(test_sscanf_hexadecimal) {
  int x;
  int result = s21_sscanf("0x1A3", "%x", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_int_eq(x, 0x1A3);
}
END_TEST

START_TEST(test_sscanf_unsigned_int) {
  unsigned int x;
  int result = s21_sscanf("123", "%u", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_uint_eq(x, 123);
}
END_TEST

START_TEST(test_sscanf_long_int) {
  long x;
  int result = s21_sscanf("1234567890", "%ld", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_int_eq(x, 1234567890L);
}
END_TEST

START_TEST(test_sscanf_multiple_chars) {
  char x, y, z;
  int result = s21_sscanf("a b c", "%c %c %c", &x, &y, &z);
  ck_assert_int_eq(result, 3);
  ck_assert_int_eq(x, 'a');
  ck_assert_int_eq(y, 'b');
  ck_assert_int_eq(z, 'c');
}
END_TEST

START_TEST(test_sscanf_4long_long_int) {
  long long x;
  int result = s21_sscanf("123456789012345", "%lld", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_int_eq(x, 123456789012345LL);
}
END_TEST

START_TEST(test_sscanf_4unsigned_long_long_int) {
  unsigned long long x;
  int result = s21_sscanf("123456789012345", "%llu", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_uint_eq(x, 123456789012345ULL);
}
END_TEST

START_TEST(test_sscanf_octal) {
  int x;
  int result = s21_sscanf("0755", "%o", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_int_eq(x, 0755);
}
END_TEST

START_TEST(test_sscanf_string_with_width) {
  char x[10];
  int result = s21_sscanf("hello world", "%5s", x);
  ck_assert_int_eq(result, 1);
  ck_assert_str_eq(x, "hello");
}
END_TEST

START_TEST(test_sscanf_float_with_exponent) {
  float x;
  int result = s21_sscanf("1.23e4", "%e", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_float_eq_tol(x, 1.23e4, 0.01);
}
END_TEST

START_TEST(test_sscanf_long_double) {
  long double x;
  int result = s21_sscanf("1.23456789012345", "%Lf", &x);
  ck_assert_int_eq(result, 1);
  ck_assert_ldouble_eq_tol(x, 1.23456789012345L, 0.00000000000001L);
}
END_TEST

START_TEST(test_s21_to_upper) {
  char *result1 = s21_to_upper("hello");
  ck_assert_str_eq(result1, "HELLO");
  free(result1);

  char *result2 = s21_to_upper("Hello, World!");
  ck_assert_str_eq(result2, "HELLO, WORLD!");
  free(result2);

  char *result3 = s21_to_upper("12345");
  ck_assert_str_eq(result3, "12345");
  free(result3);

  char *result4 = s21_to_upper(S21_NULL);
  ck_assert_ptr_eq(result4, S21_NULL);
}
END_TEST

START_TEST(test_s21_to_lower) {
  char *result1 = s21_to_lower("HELLO");
  ck_assert_str_eq(result1, "hello");
  free(result1);

  char *result2 = s21_to_lower("Hello, World!");
  ck_assert_str_eq(result2, "hello, world!");
  free(result2);

  char *result3 = s21_to_lower("12345");
  ck_assert_str_eq(result3, "12345");
  free(result3);

  char *result4 = s21_to_lower(S21_NULL);
  ck_assert_ptr_eq(result4, S21_NULL);
}
END_TEST

START_TEST(test_s21_insert) {
  char *result1 = s21_insert("Hello, world!", "beautiful ", 7);
  ck_assert_str_eq(result1, "Hello, beautiful world!");
  free(result1);

  char *result2 = s21_insert("Hello", " world", 5);
  ck_assert_str_eq(result2, "Hello world");
  free(result2);

  char *result3 = s21_insert("Hello", " world", 100);
  ck_assert_ptr_eq(result3, S21_NULL);
}
END_TEST

START_TEST(test_s21_trim) {
  char *result1 = s21_trim("   Hello, world!   ", " ");
  ck_assert_str_eq(result1, "Hello, world!");
  free(result1);

  char *result2 = s21_trim("\t\nHello, world!\n\t", "\t\n");
  ck_assert_str_eq(result2, "Hello, world!");
  free(result2);

  char *result3 = s21_trim(" \t\n\r\f\vHello, world! \t\n\r\f\v", S21_NULL);
  ck_assert_str_eq(result3, "Hello, world!");
  free(result3);

  char *result4 = s21_trim("", S21_NULL);
  ck_assert_str_eq(result4, "");
  free(result4);

  char *result5 = s21_trim("Hello, world!", S21_NULL);
  ck_assert_str_eq(result5, "Hello, world!");
  free(result5);

  char *result6 = s21_trim("Hello, world!", "");
  ck_assert_str_eq(result6, "Hello, world!");
  free(result6);

  char *result7 = s21_trim(" \t\n\r\f\v", S21_NULL);
  ck_assert_str_eq(result7, "");
  free(result7);
}
END_TEST

Suite *string_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("String");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_memchr);
  tcase_add_test(tc_core, test_s21_memcmp);
  tcase_add_test(tc_core, test_s21_memcpy);
  tcase_add_test(tc_core, test_s21_memset);
  tcase_add_test(tc_core, test_s21_strncat);
  tcase_add_test(tc_core, test_s21_strchr);
  tcase_add_test(tc_core, test_s21_strncmp);
  tcase_add_test(tc_core, test_s21_strncpy);
  tcase_add_test(tc_core, test_s21_strcspn);
  tcase_add_test(tc_core, test_s21_strerror);
  tcase_add_test(tc_core, test_s21_strlen);
  tcase_add_test(tc_core, test_s21_strpbrk);
  tcase_add_test(tc_core, test_s21_strrchr);
  tcase_add_test(tc_core, test_s21_strstr);
  tcase_add_test(tc_core, test_s21_strtok);
  tcase_add_test(tc_core, test_s21_strtok_empty_string);
  tcase_add_test(tc_core, test_s21_strtok_only_delimiters);
  tcase_add_test(tc_core, test_s21_strtok_no_delimiters);
  tcase_add_test(tc_core, test_s21_strtok_multiple_delimiters);

  suite_add_tcase(s, tc_core);
  return s;
}

Suite *sprintf_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Sprintf");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_handle_int);
  tcase_add_test(tc_core, test_handle_float);
  tcase_add_test(tc_core, test_handle_exp);
  tcase_add_test(tc_core, test_handle_gen);
  tcase_add_test(tc_core, test_handle_hex);
  tcase_add_test(tc_core, test_handle_char);
  tcase_add_test(tc_core, test_handle_str);
  tcase_add_test(tc_core, test_handle_oct);
  tcase_add_test(tc_core, test_handle_pointer);
  tcase_add_test(tc_core, test_handle_unsigned);
  tcase_add_test(tc_core, test_flags_and_width);
  tcase_add_test(tc_core, test_edge_cases);

  suite_add_tcase(s, tc_core);
  return s;
}

Suite *sscanf_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Sscanf");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_sscanf_int);
  tcase_add_test(tc_core, test_sscanf_float);
  tcase_add_test(tc_core, test_sscanf_string);
  tcase_add_test(tc_core, test_sscanf_skip_whitespaces);
  tcase_add_test(tc_core, test_sscanf_mixed_type);
  tcase_add_test(tc_core, test_sscanf_width_specifier);
  tcase_add_test(tc_core, test_sscanf_n_assignment);
  tcase_add_test(tc_core, s21_sscanf_test_17_o_option);
  tcase_add_test(tc_core, s21_sscanf_test_18_o_option);
  tcase_add_test(tc_core, test_sscanf_spec_i_int1);
  tcase_add_test(tc_core, test_sscanf_spec_i_int2);
  tcase_add_test(tc_core, test_sscanf_hex);
  tcase_add_test(tc_core, test_sscanf_char);
  tcase_add_test(tc_core, test_sscanf_negative_float);
  tcase_add_test(tc_core, test_sscanf_hexadecimal);
  tcase_add_test(tc_core, test_sscanf_unsigned_int);
  tcase_add_test(tc_core, test_sscanf_long_int);
  tcase_add_test(tc_core, test_sscanf_pointer);
  tcase_add_test(tc_core, test_sscanf_negative_int);
  tcase_add_test(tc_core, test_sscanf_multiple_chars);
  tcase_add_test(tc_core, test_sscanf_4long_long_int);
  tcase_add_test(tc_core, test_sscanf_4unsigned_long_long_int);
  tcase_add_test(tc_core, test_sscanf_string_with_width);
  tcase_add_test(tc_core, test_sscanf_float_with_exponent);
  tcase_add_test(tc_core, test_sscanf_octal);
  tcase_add_test(tc_core, test_sscanf_long_double);

  suite_add_tcase(s, tc_core);
  return s;
}

Suite *bonus_suite(void) {
  Suite *s;
  TCase *tc_core;

  s = suite_create("Bonus");
  tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_s21_to_upper);
  tcase_add_test(tc_core, test_s21_to_lower);
  tcase_add_test(tc_core, test_s21_insert);
  tcase_add_test(tc_core, test_s21_trim);

  suite_add_tcase(s, tc_core);
  return s;
}

int main(void) {
  int number_failed;
  SRunner *sr = srunner_create(string_suite());

  srunner_add_suite(sr, sprintf_suite());
  srunner_add_suite(sr, sscanf_suite());
  srunner_add_suite(sr, bonus_suite());

  srunner_run_all(sr, CK_NORMAL);
  number_failed = srunner_ntests_failed(sr);
  srunner_free(sr);

  return (number_failed == 0) ? EXIT_SUCCESS : EXIT_FAILURE;
}
