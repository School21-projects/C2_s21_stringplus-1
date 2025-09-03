#include <limits.h>

#include "../s21_string.h"

static void s21_handle_flags(const char **format, int *plus_flag,
                             int *minus_flag, int *space_flag, int *hash_flag,
                             int *zero_flag, int *width, int *precision,
                             int *length) {
  *plus_flag = 0;
  *minus_flag = 0;
  *space_flag = 0;
  *hash_flag = 0;
  *zero_flag = 0;
  *width = 0;
  *precision = -1;
  *length = 0;
  while (**format == '+' || **format == '-' || **format == ' ' ||
         **format == '#' || **format == '0') {
    if (**format == '+') *plus_flag = 1;
    if (**format == '-') *minus_flag = 1;
    if (**format == ' ') *space_flag = 1;
    if (**format == '#') *hash_flag = 1;
    if (**format == '0') *zero_flag = 1;
    (*format)++;
  }
  if (**format == '*') {
    *width = -2;
    (*format)++;
  } else {
    while (**format >= '0' && **format <= '9') {
      *width = *width * 10 + (**format - '0');
      (*format)++;
    }
  }
  if (**format == '.') {
    (*format)++;
    if (**format == '*') {
      *precision = -2;
      (*format)++;
    } else {
      *precision = 0;
      while (**format >= '0' && **format <= '9') {
        *precision = *precision * 10 + (**format - '0');
        (*format)++;
      }
    }
  }
  if (**format == 'h' || **format == 'l' || **format == 'L') {
    *length = **format;
    (*format)++;
  }
}

static void s21_pad_with_char(char **str, int len, int width, int minus_flag,
                              char pad_char) {
  int padding = width - len;
  if (padding > 0) {
    if (minus_flag) {
      while (len < width) {
        *(*str)++ = pad_char;
        len++;
      }
    } else {
      for (int i = 0; i < padding; i++) {
        *(*str)++ = pad_char;
      }
    }
  }
}

static void s21_handle_char(char **str, va_list args, int width,
                            int minus_flag) {
  char char_val = (char)va_arg(args, int);
  if (!minus_flag) {
    s21_pad_with_char(str, 1, width, minus_flag, ' ');
  }
  *(*str)++ = char_val;
  if (minus_flag) {
    s21_pad_with_char(str, 1, width, minus_flag, ' ');
  }
}

static void s21_handle_int(char **str, va_list args, int plus_flag,
                           int space_flag, int width, int minus_flag,
                           int zero_flag, int length) {
  long int int_val =
      (length == 'l') ? va_arg(args, long int) : va_arg(args, int);
  char num_str[50];
  int num_index = 0;
  s21_int_to_str(int_val, num_str, &num_index);
  num_str[num_index] = '\0';
  int len = s21_strlen(num_str);
  int padding_len = width - len;
  if (int_val >= 0) {
    if (plus_flag) {
      *(*str)++ = '+';
    } else if (space_flag) {
      *(*str)++ = ' ';
    }
  } else {
    num_index--;
  }
  if (!minus_flag) {
    if (zero_flag) {
      while (padding_len-- > 0) {
        *(*str)++ = '0';
      }
    } else {
      while (padding_len-- > 0) {
        *(*str)++ = ' ';
      }
    }
  }
  s21_strncpy(*str, num_str, len);
  *str += len;
  if (minus_flag) {
    while (padding_len-- > 0) {
      *(*str)++ = ' ';
    }
  }
}

static void s21_handle_unsigned(char **str, va_list args, int width,
                                int minus_flag, int zero_flag, int precision,
                                int length) {
  unsigned long long uint_val;
  if (length == 'l') {
    uint_val = va_arg(args, unsigned long);
  } else if (length == 'h') {
    uint_val = (unsigned short)va_arg(args, unsigned int);
  } else {
    uint_val = va_arg(args, unsigned int);
  }
  char num_str[50];
  int num_len = 0;
  char temp[20];
  int temp_index = 0;
  do {
    temp[temp_index++] = (uint_val % 10) + '0';
    uint_val /= 10;
  } while (uint_val);
  while (temp_index < precision) {
    temp[temp_index++] = '0';
  }
  for (int i = temp_index - 1; i >= 0; i--) {
    num_str[num_len++] = temp[i];
  }
  if (!minus_flag) {
    s21_pad_with_char(str, num_len, width, minus_flag, zero_flag ? '0' : ' ');
  }
  for (int i = 0; i < num_len; i++) {
    *(*str)++ = num_str[i];
  }
  if (minus_flag) {
    s21_pad_with_char(str, num_len, width, minus_flag, ' ');
  }
}

static void s21_handle_float(char **str, va_list args, int plus_flag,
                             int space_flag, int width, int minus_flag,
                             int zero_flag, int precision, int has_precision) {
  double float_val = va_arg(args, double);
  char float_str[100];
  if (has_precision) {
    s21_float_to_str(float_val, float_str, precision);
  } else {
    s21_float_to_str(float_val, float_str, 6);
  }
  int len = s21_strlen(float_str);
  if (float_val >= 0) {
    if (plus_flag) {
      *(*str)++ = '+';
      len++;
    } else if (space_flag) {
      *(*str)++ = ' ';
      len++;
    }
  }
  int total_len = len;
  if (width > total_len) {
    int padding_len = width - total_len;
    if (!minus_flag) {
      char pad_char = zero_flag ? '0' : ' ';
      for (int i = 0; i < padding_len; i++) {
        *(*str)++ = pad_char;
      }
    }
  }
  s21_strncpy(*str, float_str, len);
  *str += len;
  if (minus_flag) {
    int padding_len = width - total_len;
    for (int i = 0; i < padding_len; i++) {
      *(*str)++ = ' ';
    }
  }
}

static void s21_handle_string(char **str, va_list args, int width,
                              int minus_flag, int precision) {
  char *str_val = va_arg(args, char *);
  int str_len = s21_strlen(str_val);
  if (precision >= 0 && precision < str_len) {
    str_len = precision;
  }
  if (!minus_flag) {
    s21_pad_with_char(str, str_len, width, minus_flag, ' ');
  }
  for (int i = 0; i < str_len; i++) {
    *(*str)++ = str_val[i];
  }
  if (minus_flag) {
    s21_pad_with_char(str, str_len, width, minus_flag, ' ');
  }
}

static void s21_handle_hex(char **str, va_list args, int width, int minus_flag,
                           int zero_flag, int hash_flag, int length,
                           int uppercase) {
  unsigned long long hex_val;
  if (length == 'l') {
    hex_val = va_arg(args, unsigned long);
  } else if (length == 'h') {
    hex_val = (unsigned short)va_arg(args, unsigned int);
  } else {
    hex_val = va_arg(args, unsigned int);
  }
  char hex_str[50];
  int hex_len = 0;
  const char *digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
  char temp[20];
  char *ptr = temp + sizeof(temp) - 1;
  *ptr = '\0';
  if (hex_val == 0) {
    *--ptr = '0';
  } else {
    while (hex_val > 0) {
      *--ptr = digits[hex_val % 16];
      hex_val /= 16;
    }
  }
  while (*ptr) {
    hex_str[hex_len++] = *ptr++;
  }
  hex_str[hex_len] = '\0';
  if (hash_flag) {
    if (uppercase) {
      *(*str)++ = '0';
      *(*str)++ = 'X';
    } else {
      *(*str)++ = '0';
      *(*str)++ = 'x';
    }
    hex_len += 2;
  }
  if (!minus_flag) {
    int padding = width - hex_len;
    if (padding > 0) {
      char pad_char = zero_flag ? '0' : ' ';
      for (int i = 0; i < padding; i++) {
        *(*str)++ = pad_char;
      }
    }
  }
  for (int i = 0; i < hex_len - (hash_flag ? 2 : 0); i++) {
    *(*str)++ = hex_str[i];
  }
  if (minus_flag) {
    int padding = width - hex_len;
    if (padding > 0) {
      for (int i = 0; i < padding; i++) {
        *(*str)++ = ' ';
      }
    }
  }
}

static void s21_handle_oct(char **str, va_list args, int width, int minus_flag,
                           int zero_flag, int hash_flag, int length) {
  unsigned long long oct_val;
  if (length == 'l') {
    oct_val = va_arg(args, unsigned long);
  } else if (length == 'h') {
    oct_val = (unsigned short)va_arg(args, unsigned int);
  } else {
    oct_val = va_arg(args, unsigned int);
  }
  char oct_str[50];
  s21_oct_to_str(oct_val, oct_str);
  int oct_len = s21_strlen(oct_str);
  if (hash_flag && oct_val != 0) {
    oct_len += 1;
  }
  if (!minus_flag) {
    s21_pad_with_char(str, oct_len, width, minus_flag, zero_flag ? '0' : ' ');
  }
  if (hash_flag && oct_val != 0) {
    *(*str)++ = '0';
  }
  for (int i = 0; oct_str[i]; i++) {
    *(*str)++ = oct_str[i];
  }
  if (minus_flag) {
    s21_pad_with_char(str, oct_len, width, minus_flag, ' ');
  }
}

static void s21_handle_pointer(char **str, va_list args, int width,
                               int minus_flag) {
  void *ptr_val = va_arg(args, void *);
  char ptr_str[50];
  s21_ptr_to_str(ptr_val, ptr_str);
  int ptr_len = s21_strlen(ptr_str);
  if (width > ptr_len) {
    int padding = width - ptr_len;
    if (!minus_flag) {
      for (int i = 0; i < padding; i++) {
        *(*str)++ = ' ';
      }
    }
    for (int i = 0; ptr_str[i]; i++) {
      *(*str)++ = ptr_str[i];
    }
    if (minus_flag) {
      for (int i = 0; i < padding; i++) {
        *(*str)++ = ' ';
      }
    }
  } else {
    for (int i = 0; ptr_str[i]; i++) {
      *(*str)++ = ptr_str[i];
    }
  }
}

static void s21_handle_exp(char **str, va_list args, int plus_flag,
                           int space_flag, int width, int minus_flag,
                           int precision, int spec) {
  double float_val = va_arg(args, double);
  char temp_str[100];
  s21_float_to_exp_str(float_val, temp_str, precision, spec == 'E', plus_flag);
  int len = s21_strlen(temp_str);
  if (space_flag && !plus_flag && !(*temp_str == '-' || *temp_str == '+')) {
    if (width > len) {
      (*str) += width - len - 1;
      **str = ' ';
      (*str)++;
    } else {
      **str = ' ';
      (*str)++;
    }
  }
  if (!minus_flag) {
    s21_pad_with_char(str, len, width, minus_flag, ' ');
  }
  s21_strncpy(*str, temp_str, len);
  *str += len;
  if (minus_flag) {
    s21_pad_with_char(str, len, width, minus_flag, ' ');
  }
}

static void s21_handle_gen(char **str, va_list args, int plus_flag,
                           int space_flag, int zero_flag, int width,
                           int minus_flag, int precision, int has_precision,
                           int uppercase) {
  double float_val = va_arg(args, double);
  char float_str[100];
  if (has_precision) {
    s21_gen_to_str(float_val, float_str, precision, uppercase, plus_flag,
                   space_flag);
  } else {
    s21_gen_to_str(float_val, float_str, 6, uppercase, plus_flag, space_flag);
  }
  int len = s21_strlen(float_str);
  char pad_char = ' ';
  if (zero_flag && !minus_flag) {
    pad_char = '0';
  }
  if (!minus_flag) {
    if (space_flag && !plus_flag && float_val >= 0) {
      if (width > len) {
        width--;
        *(*str)++ = ' ';
        len++;
      }
    }
    s21_pad_with_char(str, len, width, minus_flag, pad_char);
  }
  s21_strncpy(*str, float_str, len);
  *str += len;
  if (minus_flag) {
    s21_pad_with_char(str, len, width, minus_flag, ' ');
  }
}
void s21_int_to_str(int number, char *str, int *index) {
  if (number == INT_MIN) {
    const char *min_int_str = "-2147483648";
    while (*min_int_str) {
      str[(*index)++] = *min_int_str++;
    }
    return;
  }
  int is_negative = 0;
  if (number < 0) {
    is_negative = 1;
    number = -number;
  }
  char temp[20];
  int temp_index = 0;
  do {
    temp[temp_index++] = (number % 10) + '0';
    number /= 10;
  } while (number);
  if (is_negative) {
    temp[temp_index++] = '-';
  }
  for (int i = temp_index - 1; i >= 0; i--) {
    str[*index] = temp[i];
    (*index)++;
  }
}

void s21_float_to_str(double value, char *str, int precision) {
  int index = 0;
  if (value < 0) {
    str[index++] = '-';
    value = -value;
  }
  int int_part = (int)value;
  double frac_part = value - int_part;
  char int_str[50];
  int int_index = 0;
  s21_int_to_str(int_part, int_str, &int_index);
  for (int i = 0; i < int_index; i++) {
    str[index++] = int_str[i];
  }
  if (precision > 0) {
    str[index++] = '.';
    double factor = pow(10.0, precision);
    int rounded_frac = (int)round(frac_part * factor);
    for (int i = 0; i < precision; i++) {
      int digit = rounded_frac % 10;
      str[index + (precision - i - 1)] = digit + '0';
      rounded_frac /= 10;
    }
    index += precision;
  }
  str[index] = '\0';
}

void s21_float_to_exp_str(double value, char *str, int precision, int uppercase,
                          int plus_flag) {
  if (precision < 0) precision = 6;
  int index = 0;
  if (value < 0) {
    str[index++] = '-';
    value = -value;
  } else if (plus_flag) {
    str[index++] = '+';
  }
  int exponent = 0;
  double abs_value = fabs(value);
  if (abs_value != 0) {
    while (abs_value >= 10.0) {
      abs_value /= 10.0;
      exponent++;
    }
    while (abs_value < 1.0) {
      abs_value *= 10.0;
      exponent--;
    }
  }
  char temp[100];
  int temp_index = 0;
  int int_part = (int)abs_value;
  abs_value -= int_part;
  char int_str[50];
  int int_index = 0;
  s21_int_to_str(int_part, int_str, &int_index);
  for (int i = 0; i < int_index; i++) {
    temp[temp_index++] = int_str[i];
  }
  if (precision > 0) {
    temp[temp_index++] = '.';
    double factor = pow(10.0, precision);
    int rounded_frac = (int)round(abs_value * factor);
    char frac_str[50];
    int frac_index = 0;
    s21_int_to_str(rounded_frac, frac_str, &frac_index);
    int leading_zeros = precision - frac_index;
    if (leading_zeros > 0) {
      for (int i = 0; i < leading_zeros; i++) {
        temp[temp_index++] = '0';
      }
    }
    for (int i = 0; i < frac_index; i++) {
      temp[temp_index++] = frac_str[i];
    }
  }
  temp[temp_index] = '\0';
  for (int i = 0; i < temp_index; i++) {
    str[index++] = temp[i];
  }
  str[index++] = uppercase ? 'E' : 'e';
  str[index++] = (exponent >= 0) ? '+' : '-';
  exponent = abs(exponent);
  char exp_str[20];
  int exp_index = 0;
  s21_int_to_str(exponent, exp_str, &exp_index);
  if (exponent < 10) {
    str[index++] = '0';
  }
  for (int i = 0; i < exp_index; i++) {
    str[index++] = exp_str[i];
  }
  str[index] = '\0';
}
static void remove_zero_before_exponent(char *str) {
  char *p = str;
  while (*p != '\0') {
    if (*p == 'e' || *p == 'E') {
      if (p > str && *(p - 1) == '0') {
        char *q = p - 1;
        while (*q != '\0') {
          *q = *(q + 1);
          q++;
        }
        return;
      }
    }
    p++;
  }
}

void s21_gen_to_str(double value, char *str, int precision, int uppercase,
                    int plus_flag, int space_flag) {
  int count = 0;
  int abs_num = value < 0 ? -value : value;
  while (abs_num > 0) {
    abs_num /= 10;
    count++;
  }
  int index = 0;
  if (value < 0) {
    str[index++] = '-';
    value = -value;
  } else if (plus_flag) {
    str[index++] = '+';
  } else if (space_flag) {
    str[index++] = ' ';
  }
  if (count > precision) {
    s21_float_to_exp_str(value, str, precision - 1, uppercase, plus_flag);
    remove_zero_before_exponent(str);
    return;
  } else {
    value = round(value);
    int int_part = (int)value;
    s21_int_to_str(int_part, str, &index);
    str[index] = '\0';
    return;
  }
}

void s21_oct_to_str(unsigned int number, char *str) {
  int index = 0;
  if (number == 0) {
    str[index++] = '0';
  } else {
    while (number != 0) {
      str[index++] = (number % 8) + '0';
      number /= 8;
    }
  }
  str[index] = '\0';
  for (int i = 0; i < index / 2; i++) {
    char temp = str[i];
    str[i] = str[index - i - 1];
    str[index - i - 1] = temp;
  }
}

void s21_ptr_to_str(void *ptr, char *str) {
  unsigned long address = (unsigned long)ptr;
  const char digits[] = "0123456789abcdef";
  char temp[50];
  int index = 0;
  temp[index++] = '0';
  temp[index++] = 'x';
  int leading_zero = 1;
  for (int i = sizeof(void *) * 2 - 1; i >= 0; i--) {
    int digit = (address >> (i * 4)) & 0xF;
    if (digit != 0 || !leading_zero || i == 0) {
      temp[index++] = digits[digit];
      leading_zero = 0;
    }
  }
  temp[index] = '\0';
  for (int i = 0; temp[i]; i++) {
    str[i] = temp[i];
  }
  str[index] = '\0';
}

int s21_sprintf(char *str, const char *format, ...) {
  va_list args;
  va_start(args, format);
  char *start = str;
  while (*format) {
    if (*format == '%') {
      format++;
      int plus_flag, minus_flag, space_flag, hash_flag, zero_flag, width,
          precision, length;
      s21_handle_flags(&format, &plus_flag, &minus_flag, &space_flag,
                       &hash_flag, &zero_flag, &width, &precision, &length);
      if (width == -2) {
        width = va_arg(args, int);
        if (width < 0) {
          minus_flag = 1;
          width = -width;
        }
      }
      if (precision == -2) {
        precision = va_arg(args, int);
      }
      switch (*format) {
        case 'c':
          s21_handle_char(&str, args, width, minus_flag);
          break;
        case 'd':
        case 'i':
          s21_handle_int(&str, args, plus_flag, space_flag, width, minus_flag,
                         zero_flag, length);
          break;
        case 's':
          s21_handle_string(&str, args, width, minus_flag, precision);
          break;
        case 'u':
          s21_handle_unsigned(&str, args, width, minus_flag, zero_flag,
                              precision, length);
          break;
        case 'x':
          s21_handle_hex(&str, args, width, minus_flag, zero_flag, hash_flag,
                         length, 0);
          break;
        case 'X':
          s21_handle_hex(&str, args, width, minus_flag, zero_flag, hash_flag,
                         length, 1);
          break;
        case 'o':
          s21_handle_oct(&str, args, width, minus_flag, zero_flag, hash_flag,
                         length);
          break;
        case 'p':
          s21_handle_pointer(&str, args, width, minus_flag);
          break;
        case 'f':
          s21_handle_float(&str, args, plus_flag, space_flag, width, minus_flag,
                           zero_flag, precision, precision != -1);
          break;
        case 'e':
        case 'E':
          s21_handle_exp(&str, args, plus_flag, space_flag, width, minus_flag,
                         precision, *format);
          break;
        case 'g':
        case 'G':
          s21_handle_gen(&str, args, plus_flag, space_flag, zero_flag, width,
                         minus_flag, precision, precision != -1,
                         *format == 'G');
          break;
        case '%':
          *str++ = '%';
          break;
        default:
          *str++ = '%';
          *str++ = *format;
          break;
      }
    } else {
      *str++ = *format;
    }
    format++;
  }
  *str = '\0';
  va_end(args);
  return str - start;
}