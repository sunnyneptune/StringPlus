#include <math.h>
#include <stdarg.h>

#include "common.h"
#include "templates/input_int_by_flag.h"

#define SCI 0
#define DEC 1
#define SHO 2

typedef struct {
  int width;
  int precision;
  int counter;
  char width_filler;
  unsigned short plus_f : 1;
  unsigned short minus_f : 1;
  unsigned short space_f : 1;
  unsigned short zero_f : 1;
  unsigned short sharp_f : 1;
  unsigned short h_l : 2;
  unsigned short l_l : 2;
  unsigned short L_l : 1;
  unsigned short offset : 1;
  unsigned short precision_mode : 1;
} arg_info;

const char *s21_parse_flags(const char *format, arg_info *info);
const char *s21_parse_width(const char *format, arg_info *info, va_list args);
const char *s21_parse_precision(const char *format, arg_info *info,
                                va_list args);
const char *s21_parse_length(const char *format, arg_info *info);
const char *s21_parse_ulong_variants(const char *format, va_list args,
                                     int *out);

char *s21_insert_arg(char *str, char spec, arg_info *info, va_list args);
long double s21_float_read(arg_info *info, va_list args);

void s21_print_scientific(char *str, long double value, char E, long double exp,
                          arg_info *info);
void s21_print_float(char *str, long double value, char mode, char uc,
                     arg_info *info);
void s21_print_float_short(char *str, long double value, char uc,
                           long double exp, arg_info *info);
void s21_print_pointer(char *str, unsigned long int integral, arg_info *info);
unsigned long int s21_input_pointer(va_list args);
void s21_print_int(char *str, long double integral, arg_info *info, int base,
                   int upper);
void s21_print_uint(char *str, unsigned long long val, arg_info *info, int base,
                    int upper);
void s21_print_decimal_float(char *str, long double floating, arg_info *info);
void s21_print_char(char *str, int ch, arg_info *info);
void s21_print_str(char *str, char *in_str, arg_info *info);

int s21_pointer_to_str(char *str, unsigned long integral);
int s21_int_to_str(char *str, long double value, int base, int upper);

int s21_fill(char *str, char c, char right, char offset, int width,
             int counter);
long double s21_align_sign(char *str, long double value, arg_info *info);
char get_digit(long double digit, int upper);
char s21_set_double_length(const char **pformat);
void s21_rshift(char *begin, char *end, unsigned int n);
int s21_remove_trail_zeroes(long double value, long double *result);
char s21_rounding_one(const long double *val);
long double s21_split_float(long double val, long double *integ, int precision);

int s21_sprintf(char *str, const char *format, ...) {
  int count = 0;
  va_list args;
  va_start(args, format);
  int error = 0;
  for (; !error && *format; format++, str++) {
    if (*format == '%') {
      arg_info info = {.width_filler = ' ', .precision = -1};
      format = s21_parse_flags(format + 1, &info);
      format = s21_parse_width(format, &info, args);
      format = s21_parse_precision(format, &info, args);
      format = s21_parse_length(format, &info);
      str = s21_insert_arg(str, *format, &info, args);
      if (info.counter < 0) {
        error = 1;
      } else {
        count += info.counter;
      }
    } else {
      *str = *format;
      count++;
    }
  }
  *str = 0;
  va_end(args);
  str[count] = 0;
  if (error) count = -1;
  return count;
}

char *s21_insert_arg(char *str, char spec, arg_info *inf, va_list args) {
  switch (spec) {
    case 'c':
      s21_print_char(str, va_arg(args, int), inf);
      break;
    case 'd':
    case 'i':
      s21_print_int(str, s21_input__int(inf->h_l, inf->l_l, args), inf, 10, 0);
      break;
    case 'u':
      s21_print_uint(str, s21_input_unsigned_int(inf->h_l, inf->l_l, args), inf,
                     10, 0);
      break;
    case 'G':
    case 'g':
      s21_print_float(str, s21_float_read(inf, args), SHO, spec == 'G', inf);
      break;
    case 'f':
      s21_print_float(str, s21_float_read(inf, args), DEC, 0, inf);
      break;
    case 'e':
    case 'E':
      s21_print_float(str, s21_float_read(inf, args), SCI, spec == 'E', inf);
      break;
    case 's':
      s21_print_str(str, va_arg(args, char *), inf);
      break;
    case 'o':
      s21_print_uint(str, s21_input_unsigned_int(inf->h_l, inf->l_l, args), inf,
                     8, 0);
      break;
    case 'x':
      s21_print_uint(str, s21_input_unsigned_int(inf->h_l, inf->l_l, args), inf,
                     16, 0);
      break;
    case 'X':
      s21_print_uint(str, s21_input_unsigned_int(inf->h_l, inf->l_l, args), inf,
                     16, 1);
      break;
    case 'p':
      s21_print_pointer(str, s21_input_pointer(args), inf);
      break;
    default:
      inf->counter = -1;
      break;
  }
  if (inf->counter >= 0)
    inf->counter +=
        s21_fill(str, inf->width_filler, inf->minus_f,
                 inf->offset & inf->zero_f, inf->width, inf->counter);
  return str + inf->counter - 1;
}

void s21_print_uint(char *str, unsigned long long val, arg_info *info, int base,
                    int upper) {
  info->space_f = 0;
  info->plus_f = 0;
  s21_print_int(str, val, info, base, upper);
}

unsigned long int s21_input_pointer(va_list args) {
  void *ptr = va_arg(args, void *);
  return (unsigned long int)ptr;
}

int s21_pointer_to_str(char *str, unsigned long int value) {
  int count = 0;
  if (!value) {
    *str = '0';
    count += 1;
  } else {
    for (char *sstr = str; value; sstr++, count++) {
      unsigned long int unit = value % 16;
      value /= 16;
      *sstr = get_digit(unit, 0);
    }
    s21_inverse_str(str, count);
  }
  return count;
}

void s21_print_pointer(char *str, unsigned long int integral, arg_info *info) {
  info->space_f = 0;
  info->plus_f = 0;
  info->zero_f = 0;
  *str = '0';
  *(str + 1) = 'x';
  info->counter += s21_pointer_to_str(str + info->offset + 2, integral) + 2;
}

void s21_print_int(char *str, long double integral, arg_info *info, int base,
                   int upper) {
  int hex_offset = 0;
  int oct_offset = 0;
  if (info->precision < 0) info->precision = 1;
  if (info->sharp_f && integral) {
    if (base == 8) {
      *str = '0';
      oct_offset = 1;
    } else if (base == 16) {
      char x = 'x';
      if (upper) x = 'X';
      *str = '0';
      *(str + 1) = x;
      hex_offset = 2;
    }
  }
  if (integral || info->precision) {
    integral = s21_align_sign(str, integral, info);
    info->counter +=
        s21_int_to_str(str + info->offset + hex_offset + oct_offset, integral,
                       base, upper) +
        oct_offset;
    if (info->precision > 0)
      info->counter +=
          s21_fill(str + info->offset + hex_offset, '0', 0,
                   info->offset & info->zero_f, info->precision, info->counter);
    info->counter += info->offset + hex_offset;
  }
}

int s21_int_to_str(char *str, long double value, int base, int upper) {
  int count = 0;
  if (!value) {
    *str = '0';
    count = 1;
  } else {
    for (char *sstr = str; value; sstr++, count++) {
      long double unit = fmodl(value, base);
      value = truncl(value / base);
      *sstr = get_digit(unit, upper);
    }
    s21_inverse_str(str, count);
  }
  return count;
}

char get_digit(long double digit, int upper) {
  char res = (int)digit;
  if (digit < 10) {
    res += '0';
  } else {
    res += (upper ? 'A' : 'a') - 10;
  }
  return res;
}

void s21_print_char(char *str, int ch, arg_info *info) {
  *str = (char)ch;
  info->width_filler = ' ';
  info->offset = 0;
  info->counter = 1;
}

long double s21_align_sign(char *str, long double value, arg_info *info) {
  if (signbit(value)) {
    *str = '-';
    value = -value;
    info->offset = 1;
  } else if (info->plus_f) {
    *str = '+';
    info->offset = 1;
  } else if (info->space_f) {
    *str = ' ';
    info->offset = 1;
  }
  return value;
}

void s21_print_float(char *str, long double value, char mode, char uc,
                     arg_info *info) {
  if (info->precision == -1) info->precision = 6;
  value = s21_align_sign(str, value, info);
  info->counter += info->offset;
  if (isfinite(value)) {
    switch (mode) {
      case 0:
        s21_print_scientific(str, value, uc, log10l(value), info);
        break;
      case 1:
        s21_print_decimal_float(str, value, info);
        break;
      default:
        s21_print_float_short(str, value, uc, log10l(value), info);
        break;
    }
  } else {
    info->counter += 3;
    str += info->offset;
    const char *nan_str = "nan";
    const char *inf_str = "inf";
    if (uc) {
      nan_str = "NAN";
      inf_str = "INF";
    }
    if (isnan(value))
      s21_memcpy(str, nan_str, 3);
    else
      s21_memcpy(str, inf_str, 3);
  }
}

void s21_print_float_short(char *str, long double value, char uc,
                           long double exp, arg_info *info) {
  int exp_i = (int)floorl(exp);
  info->precision_mode = !info->sharp_f;
  if (!isfinite(exp)) {
    info->precision = 0;
    s21_print_decimal_float(str, value, info);
  } else if (exp_i < -4 || (exp_i > 0 && exp_i >= info->precision)) {
    info->precision--;
    s21_print_scientific(str, value, uc, exp, info);
  } else {
    if (exp_i < 0)
      info->precision += -1 - exp_i;
    else
      info->precision -= 1 + exp_i;
    s21_print_decimal_float(str, value, info);
  }
}

void s21_print_decimal_float(char *str, long double floating, arg_info *info) {
  long double integ, frac = s21_split_float(floating, &integ, info->precision);
  info->counter += s21_int_to_str(str + info->counter, integ, 10, 0);
  if (info->precision_mode) {
    if (frac)
      info->precision -= s21_remove_trail_zeroes(frac, &frac);
    else
      info->precision = 0;
  }
  if (info->precision > 0 || info->sharp_f) str[++info->counter - 1] = '.';
  int frac_width = 0;
  if (frac) frac_width = s21_int_to_str(str + info->counter, frac, 10, 0);
  info->counter +=
      s21_fill(str + info->counter, '0', 0, 0, info->precision, frac_width) +
      frac_width;
}

long double s21_split_float(long double val, long double *integ,
                            int precision) {
  long double frac = modfl(val, integ);
  const long double div = powl(10, precision);
  frac *= div;
  const long double fracfrac = modfl(frac, &frac);
  frac += s21_rounding_one(&fracfrac);
  val = *integ + frac / div;
  modfl(val, integ);
  if (!precision) frac = 0;
  return frac;
}

char s21_rounding_one(const long double *val) {
  return *val > 0.5L || (*val == 0.5L && ((int)fmodl(*val, 10) % 2));
}

int s21_remove_trail_zeroes(long double value, long double *result) {
  int dp = 0;
  for (*result = value; !fmodl(*result, 10); *result /= 10, dp++);
  return dp;
}

long double s21_float_read(arg_info *info, va_list args) {
  long double result;
  if (info->L_l)
    result = va_arg(args, long double);
  else
    result = va_arg(args, double);
  return result;
}

void s21_print_str(char *str, char *in_str, arg_info *info) {
  int in_str_len = (int)s21_strlen(in_str);
  if (info->precision == -1 || in_str_len < info->precision)
    info->counter = in_str_len;
  else
    info->counter = info->precision;
  s21_memcpy(str, in_str, info->counter);
  info->offset = 0;
  info->width_filler = ' ';
}

void s21_print_scientific(char *str, long double value, char E,
                          long double exp_float, arg_info *info) {
  int exp = 0;
  long double man = 0;
  if (isfinite(exp_float)) {
    exp = (int)floorl(exp_float);
    man = value / powl(10, exp);
  }
  s21_print_decimal_float(str, man, info);
  char e_sign = 'e';
  if (E) e_sign = 'E';
  *(str + info->counter++) = e_sign;
  arg_info local_info = {.plus_f = 1, .precision = 2};
  s21_print_int(str + info->counter, exp, &local_info, 10, 0);
  info->counter += local_info.counter;
}

int s21_fill(char *str, char c, char right, char offset, int width,
             int counter) {
  int shift = 0;
  if (width > counter) {
    shift = width - counter;
    if (right) {
      s21_memset(str + counter, c, shift);
    } else {
      s21_rshift(str + offset, str + counter, shift);
      s21_memset(str + offset, c, shift);
    }
  }
  return shift;
}

void s21_rshift(char *begin, char *end, unsigned int n) {
  for (unsigned int i = 0; i < n; i++, begin++, end++) {
    for (char *p = end; p != begin; p--) {
      *p = *(p - 1);
    }
  }
}

const char *s21_parse_length(const char *format, arg_info *info) {
  switch (*format) {
    case 'h':
      info->h_l = s21_set_double_length(&format);
      break;
    case 'l':
      info->l_l = s21_set_double_length(&format);
      break;
    case 'L':
      info->L_l = 1;
      format++;
      break;
  }
  return format;
}

char s21_set_double_length(const char **pformat) {
  char out = 1;
  if (*(*pformat + 1) == **pformat) {
    out = 2;
    *pformat += 1;
  }
  *pformat += 1;
  return out;
}

const char *s21_parse_precision(const char *format, arg_info *info,
                                va_list args) {
  if (*format == '.') {
    format = s21_parse_ulong_variants(format + 1, args, &info->precision);
  }
  return format;
}

const char *s21_parse_width(const char *format, arg_info *info, va_list args) {
  return s21_parse_ulong_variants(format, args, &info->width);
}

const char *s21_parse_ulong_variants(const char *format, va_list args,
                                     int *out) {
  if (*format == '*') {
    *out = (int)va_arg(args, unsigned int);
    format++;
  } else {
    long double result;
    format = s21_read_int(format, &result);
    *out = result;
  }
  return format;
}

const char *s21_parse_flags(const char *format, arg_info *info) {
  for (int exist = 1; exist; format++) {
    switch (*format) {
      case '-':
        info->minus_f = 1;
        break;
      case '+':
        info->plus_f = 1;
        break;
      case ' ':
        info->space_f = 1;
        break;
      case '0':
        info->zero_f = 1;
        break;
      case '#':
        info->sharp_f = 1;
        break;
      default:
        exist = 0;
        format--;
        break;
    }
  }
  if (info->minus_f) info->zero_f = 0;
  if (info->zero_f) info->width_filler = '0';
  return format;
}
