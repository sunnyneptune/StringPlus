#include "common.h"

const char *s21_read_int(const char *str, long double *result) {
  const char *adm_chars = "0123456789";
  *result = 0;
  for (; s21_strchr(adm_chars, *str); str++) {
    *result *= 10;
    *result += *str - '0';
  }
  return str;
}

void s21_inverse_str(char *str, int len) {
  for (int i = 0; i < len / 2; i++) {
    char tmp = *(str + i);
    *(str + i) = *(str + len - 1 - i);
    *(str + len - 1 - i) = tmp;
  }
}