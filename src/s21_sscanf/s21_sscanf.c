#include "s21_sscanf.h"

#include "../s21_string.h"

int s21_isdigit(char c) {
  if (c >= '0' && c <= '9') {
    return 1;
  }
  return 0;
}

int s21_isspace(int c) {
  return (c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f' ||
          c == '\r');
}

long int s21_strtol(const char *nptr, char **endptr, int base) {
  const char *p = nptr;
  long int result = 0;
  int sign = 1;

  while (s21_isspace(*p)) {
    p++;
  }

  if (*p == '-') {
    sign = -1;
    p++;
  } else if (*p == '+') {
    p++;
  }
  if (base == 0) {
    if (*p == '0') {
      base = 8;
      p++;
      if (*p == 'x' || *p == 'X') {
        base = 16;
        p++;
      }
    } else {
      base = 10;
    }
  } else if (base == 16 && *p == '0' && (p[1] == 'x' || p[1] == 'X')) {
    p += 2;
  }

  while (
      (*p >= '0' && *p <= '9') ||
      (base == 16 && ((*p >= 'a' && *p <= 'f') || (*p >= 'A' && *p <= 'F')))) {
    int digit;
    if (*p >= '0' && *p <= '9') {
      digit = *p - '0';
    } else {
      digit = tolower(*p) - 'a' + 10;
    }
    if (digit >= base) break;
    result = result * base + digit;
    p++;
  }

  if (endptr) {
    *endptr = (char *)p;
  }
  return sign * result;
}

unsigned long long s21_strtoull(const char *nptr, char **endptr, int base) {
  const char *p = nptr;
  unsigned long long result = 0;

  while (s21_isspace(*p)) {
    p++;
  }
  if (base < 2 || base > 36) {
    base = 10;
  }

  while (s21_isdigit(*p) || (*p >= 'A' && *p < 'A' + (base - 10)) ||
         (*p >= 'a' && *p < 'a' + (base - 10))) {
    int digit;
    if (s21_isdigit(*p)) {
      digit = *p - '0';
    } else if (*p >= 'A' && *p < 'A' + (base - 10)) {
      digit = *p - 'A' + 10;
    } else {
      digit = *p - 'a' + 10;
    }
    if (digit >= base) break;
    if (result > (ULLONG_MAX - digit) / base) {
      result = ULLONG_MAX;
      break;
    }

    result = result * base + digit;
    p++;
  }
  if (endptr) {
    *endptr = (char *)p;
  }

  return result;
}

long double s21_strtold(const char *nptr, char **endptr) {
  const char *p = nptr;
  long double result = 0.0L;
  long double fraction = 1.0L;
  int sign = 1;

  while (s21_isspace(*p)) {
    p++;
  }

  if (*p == '-') {
    sign = -1;
    p++;
  } else if (*p == '+') {
    p++;
  }
  while (s21_isdigit(*p)) {
    result = result * 10.0L + (*p - '0');
    p++;
  }

  if (*p == '.') {
    p++;
  }

  while (s21_isdigit(*p)) {
    fraction *= 0.1L;
    result += (*p - '0') * fraction;
    p++;
  }

  if (endptr) {
    *endptr = (char *)p;
  }

  return sign * result;
}

static int read_integer(const char **str, int *result, int width) {
  char buffer[width + 1];
  int len = 0;

  while (s21_isspace(**str)) (*str)++;

  if (**str == '-') {
    buffer[len++] = **str;
    (*str)++;
  } else if (**str == '+') {
    (*str)++;
  }

  while (**str && s21_isdigit(**str) && len < width) {
    buffer[len++] = **str;
    (*str)++;
  }
  buffer[len] = '\0';

  if (len > 0) {
    char *endptr;
    long value = s21_strtol(buffer, &endptr, 10);
    if (errno == ERANGE) return 0;
    if (endptr != buffer) {
      *result = (int)value;
      return 1;
    }
  }
  return 0;
}

static int read_unsigned_int(const char **str, unsigned int *result) {
  char *endptr;
  errno = 0;
  while (s21_isspace(**str)) (*str)++;

  if (**str == '-') {
    return 0;
  }
  unsigned long value = s21_strtoull(*str, &endptr, 10);
  if (errno == ERANGE || value > USHRT_MAX) {
    return 0;
  }

  if (endptr != *str) {
    *result = (unsigned short)value;
    *str = endptr;
    return 1;
  }
  return 0;
}

static int read_universal_int(const char **str, long long *result) {
  while (s21_isspace(**str)) {
    (*str)++;
  }
  int base = 10;
  int sign = 1;

  if (**str == '-') {
    sign = -1;
    (*str)++;
  } else if (**str == '+') {
    (*str)++;
  }

  if (**str == '0') {
    (*str)++;
    if (**str == 'x' || **str == 'X') {
      base = 16;
      (*str)++;
    } else {
      base = 8;
    }
  }

  char *endptr;
  errno = 0;
  unsigned long long value = s21_strtoull(*str, &endptr, base);

  if (errno == ERANGE) {
    if (sign == -1) {
      *result = LLONG_MIN;
    } else {
      *result = LLONG_MAX;
    }
    return 0;
  }

  if (endptr != *str) {
    *result = (long long)value * sign;
    *str = endptr;
    return 1;
  }

  return 0;
}

static int read_float(const char **str, float *result, int width) {
  char buffer[width + 1];
  int len = 0;

  while (**str && !s21_isspace((unsigned char)**str) && len < width) {
    buffer[len++] = **str;
    (*str)++;
  }
  buffer[len] = '\0';

  if (len > 0) {
    const char *p = buffer;
    double value = 0.0;
    double fraction = 1.0;
    int sign = 1;
    int exponent = 0;

    if (*p == '-') {
      sign = -1;
      p++;
    } else if (*p == '+') {
      p++;
    }

    while (*p >= '0' && *p <= '9') {
      value = value * 10.0 + (*p - '0');
      p++;
    }

    if (*p == '.') {
      p++;
      while (*p >= '0' && *p <= '9') {
        fraction *= 0.1;
        value += (*p - '0') * fraction;
        p++;
      }
    }

    if (*p == 'e' || *p == 'E') {
      p++;
      int exp_sign = 1;  // Перемещаем объявление сюда
      if (*p == '-') {
        exp_sign = -1;
        p++;
      } else if (*p == '+') {
        p++;
      }
      while (*p >= '0' && *p <= '9') {
        exponent = exponent * 10 + (*p - '0');
        p++;
      }
      exponent *= exp_sign;
    }

    if (exponent != 0) {
      value *= pow(10.0, (double)exponent);
    }

    *result = (float)(sign * value);

    return 1;
  }
  return 0;
}

static int read_string(const char **str, char *result, int width) {
  while (s21_isspace(**str)) (*str)++;

  int len = 0;

  while (**str && !s21_isspace(**str) && len < width) {
    result[len++] = **str;
    (*str)++;
  }
  result[len] = '\0';

  return len > 0;
}

static int read_char(const char **str, char *result) {
  if (**str) {
    *result = **str;
    (*str)++;
    return 1;
  }
  return 0;
}

static int read_hex(const char **str, int *result) {
  char *endptr;
  long value = s21_strtol(*str, &endptr, 16);
  if (endptr != *str) {
    if (value > INT_MAX || value < INT_MIN) {
      return 0;
    }
    *result = (int)value;
    *str = endptr;
    return 1;
  }
  return 0;
}

static int read_octal(const char **str, int *result) {
  char *endptr;
  long value = s21_strtol(*str, &endptr, 8);
  if (endptr != *str) {
    if (value > INT_MAX || value < INT_MIN) {
      return 0;
    }
    *result = (int)value;
    *str = endptr;
    return 1;
  }
  return 0;
}

static int read_pointer(const char **str, void **result) {
  char *endptr;
  errno = 0;

  if (s21_strncmp(*str, "0x", 2) == 0 || s21_strncmp(*str, "0X", 2) == 0) {
    *str += 2;
  }

  unsigned long long value = s21_strtoull(*str, &endptr, 16);
  if (endptr != *str && errno == 0) {
    *result = (void *)value;
    *str = endptr;
    return 1;
  }
  return 0;
}

static int read_long(const char **str, long *result) {
  char *endptr;
  long value = s21_strtol(*str, &endptr, 10);
  if (endptr != *str) {
    *result = value;
    *str = endptr;
    return 1;
  }
  return 0;
}

static int read_long_double(const char **str, long double *value) {
  char *endptr;
  *value = s21_strtold(*str, &endptr);
  if (*str != endptr) {
    *str = endptr;
    return 1;
  }
  return 0;
}

static void read_width(const char **format, int *width) {
  *width = 0;
  while (s21_isdigit(**format)) {
    *width = (*width * 10) + (**format - '0');
    (*format)++;
  }
}

int int_len(int value) {
  int len = 0;
  if (value == 0) {
    return 1;
  }
  if (value < 0) {
    len++;
    value = -value;
  }
  while (value > 0) {
    len++;
    value /= 10;
  }
  return len;
}

int s21_sscanf(const char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);

  int count = 0;
  int chars_read = 0;

  while (*format) {
    if (s21_isspace(*format)) {
      while (s21_isspace(*format)) format++;
      while (s21_isspace(*str)) {
        str++;
        chars_read++;
      }
    } else {
      int width = 0;
      int suppress = 0;

      if (*format == '*') {
        suppress = 1;
        format++;
      } else {
        read_width(&format, &width);
      }

      switch (*format) {
        case 'c': {
          char *char_ptr = va_arg(args, char *);
          if (read_char(&str, char_ptr)) {
            count++;
            chars_read++;
          }
          break;
        }
        case 'i': {
          long long *lli_ptr = va_arg(args, long long *);

          if (read_universal_int(&str, lli_ptr)) {
            count++;
            chars_read += int_len(*lli_ptr);
            while (s21_isspace(*str)) {
              str++;
              chars_read++;
            }
            if (*str == ',') {
              str++;
              chars_read++;
              while (s21_isspace(*str)) {
                str++;
                chars_read++;
              };
            }
          }
          break;
        }
        case 'd': {
          int *int_ptr = va_arg(args, int *);
          if (read_integer(&str, int_ptr, width > 0 ? width : 11)) {
            count++;
            chars_read += int_len(*int_ptr);
            while (s21_isspace(*str)) {
              str++;
              chars_read++;
            }
            if (*str == ',') {
              str++;
              chars_read++;
              while (s21_isspace(*str)) {
                str++;
                chars_read++;
              };
            }
          }
          break;
        }
        case 'e':
        case 'E':
        case 'g':
        case 'G':
        case 'f': {
          float *float_ptr = va_arg(args, float *);
          if (read_float(&str, float_ptr, width > 0 ? width : 100)) {
            count++;
            chars_read++;
          } else {
            va_end(args);
            return count;
          }
          break;
        }
        case 'o': {
          int *oct_ptr = va_arg(args, int *);
          if (read_octal(&str, oct_ptr)) {
            count++;
            chars_read++;
          }
          break;
        }
        case 's': {
          char *string_ptr = va_arg(args, char *);
          if (read_string(&str, string_ptr, width > 0 ? width : 100)) {
            count++;
            chars_read += s21_strlen(string_ptr);
          }
          break;
        }
        case 'u': {
          unsigned int *ui_ptr = va_arg(args, unsigned int *);
          if (read_unsigned_int(&str, ui_ptr)) {
            count++;
            chars_read++;
          }
          break;
        }
        case 'X':
        case 'x': {
          int *hex_ptr = va_arg(args, int *);
          if (read_hex(&str, hex_ptr)) {
            count++;
            chars_read++;
          }
          break;
        }
        case 'p': {
          void **ptr_ptr = va_arg(args, void **);
          if (read_pointer(&str, ptr_ptr)) {
            count++;
            chars_read++;
          }
          break;
        }
        case 'l': {
          long *long_ptr = va_arg(args, long *);
          if (read_long(&str, long_ptr)) count++;
          break;
        }
        case 'L': {
          long double *ldouble_ptr = va_arg(args, long double *);
          if (read_long_double(&str, ldouble_ptr)) count++;
          break;
        }
        case 'n': {
          if (!suppress) {
            int *n_ptr = va_arg(args, int *);
            *n_ptr = chars_read;
          }
          break;
        }
        case '%':
          break;
        default:
          break;
      }
      format++;
    }
  }

  va_end(args);
  return count;
}
