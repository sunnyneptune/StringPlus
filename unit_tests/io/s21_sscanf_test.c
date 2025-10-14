#include "common_test.h"

START_TEST(s21_sscanf_c_test) {
  char a1 = 0, a2 = 0, a3 = 0, b1 = 0, b2 = 0, b3 = 0;
  char *string = "     \n     1     2\t3";
  char *format = "%c %c %c";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3);
  int res2 = sscanf(string, format, &b1, &b2, &b3);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, b1 = 0, b2 = 0, b3 = 0;
  format = "%*c%c%c";
  string = "123.243";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3);
  res2 = sscanf(string, format, &b1, &b2, &b3);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, b1 = 0, b2 = 0, b3 = 0;
  format = "%10c%c%c";
  string = "     \n     1     2\t3";
  res2 = sscanf(string, format, &b1, &b2, &b3);
  res1 = s21_sscanf(string, format, &a1, &a2, &a3);

  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(s21_sscanf_hd_test) {
  char *format;
  char *string;
  short int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  int res1;
  int res2;

  a1 = 0, b1 = 0;
  format = "%hd";
  string = "-19214097";
  res1 = s21_sscanf(string, format, &a1);
  res2 = sscanf(string, format, &b1);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%hd%*hd%hd%hd%*hd%hd";
  string = "8910237598 7198235 710987235 98275239857";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(s21_sscanf_ld_test) {
  long int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  char *format = "%ld%ld%ld%ld";
  char *string = "891 78 -1 +2";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%ld%*ld%ld%ld%*1ld%ld";
  string = "8910237598 7198235 710987235 98275239857";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(s21_sscanf_hu_test) {
  unsigned short int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0,
                     b4 = 0;
  char *format = "%1hu%10hu%5hu%3hu";
  char *string = "891 78 -1 +2";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%3hu%*hu%hu%1hu";
  string = "8910237598 7198235 710987235 98275239857";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%16hu%1hu%*hu%1hu%1hu";
  string = "999 1 888 777 1";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(s21_sscanf_lu_test) {
  unsigned long int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0,
                    b4 = 0;
  char *format = "%lu%lu%lu%lu";
  char *string = "8910237598 7198235 710987235 98275239857";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%1hu%5hu%9hu%1hu";
  string = "1000000000000001";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  char a5 = 0, b5 = 0;
  format = "%lu%lu%c%lu%lu";
  string = "12345 -12345 -99099 +123 -3331020";
  res1 = s21_sscanf(string, format, &a1, &a2, &a5, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b5, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_uint_eq(a5, b5);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(s21_sscanf_u_test) {
  unsigned int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  char *format = "%1hu%10hu%5hu%3hu";
  char *string = "891 78 -1 +2";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%15hu%u%u%3hu";
  string = "1111";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_uint_eq(a1, b1);
  ck_assert_uint_eq(a2, b2);
  ck_assert_uint_eq(a3, b3);
  ck_assert_uint_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(sscanf_strings_mixed3) {
  char s1[BUFF_SIZE] = {'\0'};
  char s2[BUFF_SIZE] = {'\0'};
  char s3[BUFF_SIZE] = {'\0'};
  char s4[BUFF_SIZE] = {'\0'};

  char s5[BUFF_SIZE] = {'\0'};
  char s6[BUFF_SIZE] = {'\0'};
  char s7[BUFF_SIZE] = {'\0'};
  char s8[BUFF_SIZE] = {'\0'};

  long long a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0;

  const char str[] = "Aboba 123 Floppa -3 Keppa 4444Shleppa 333Anuroba 3";
  const char fstr[] = "%s%ld%s%d%s%d%s";

  int16_t res1 = s21_sscanf(str, fstr, s1, &a1, s2, &b1, s3, &c1, s4, &d1);
  int16_t res2 = s21_sscanf(str, fstr, s5, &a2, s6, &b2, s7, &c2, s8, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
  ck_assert_int_eq(c1, c2);
  ck_assert_int_eq(d1, d2);

  ck_assert_str_eq(s1, s5);
  ck_assert_str_eq(s2, s6);
  ck_assert_str_eq(s3, s7);
  ck_assert_str_eq(s4, s8);
}
END_TEST

START_TEST(sscanf_strings5) {
  char s1[BUFF_SIZE] = {'\0'};
  char s2[BUFF_SIZE] = {'\0'};
  char s3[BUFF_SIZE] = {'\0'};
  char s4[BUFF_SIZE] = {'\0'};

  char s5[BUFF_SIZE] = {'\0'};
  char s6[BUFF_SIZE] = {'\0'};
  char s7[BUFF_SIZE] = {'\0'};
  char s8[BUFF_SIZE] = {'\0'};

  const char str[] = "aboba\tshlepa\tasdfasdf\tasdfasdf";
  const char fstr[] = "%3s%3s%3s%3s";

  int16_t res1 = s21_sscanf(str, fstr, s1, s2, s3, s4);
  int16_t res2 = sscanf(str, fstr, s5, s6, s7, s8);

  ck_assert_int_eq(res1, res2);

  ck_assert_str_eq(s1, s5);
  ck_assert_str_eq(s2, s6);
  ck_assert_str_eq(s3, s7);
  ck_assert_str_eq(s4, s8);
}
END_TEST

START_TEST(sscanf_floats1) {
  long double a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0;

  const char str[] = "53.1 -4.1135 41.3333 +2.0001";
  const char fstr[] = "%Lf %Lf %Lf %Lf";

  int16_t res1 = s21_sscanf(str, fstr, &a1, &b1, &c1, &d1);
  int16_t res2 = sscanf(str, fstr, &a2, &b2, &c2, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_double_eq(a1, a2);
  ck_assert_double_eq(b1, b2);
  ck_assert_double_eq(c1, c2);
  ck_assert_double_eq(d1, d2);
}
END_TEST

START_TEST(sscanf_floats_sci1) {
  float a1 = 0, a2 = 0, b1 = 0, b2 = 0, c1 = 0, c2 = 0, d1 = 0, d2 = 0;

  const char str[] = "1.4441 1.e+4 -3.31e-4 0.444e-5";
  const char fstr[] = "%G %G %G %G";

  int16_t res1 = s21_sscanf(str, fstr, &a1, &b1, &c1, &d1);
  int16_t res2 = sscanf(str, fstr, &a2, &b2, &c2, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_double_eq(a1, a2);
  ck_assert_double_eq(b1, b2);
  ck_assert_double_eq(c1, c2);
  ck_assert_double_eq(d1, d2);
}
END_TEST

START_TEST(sscanf_buff3) {
  int32_t a1, a2;
  int32_t b1 = 0, b2 = 0;
  const char str[] = "34line35";
  const char fstr[] = "%dline%d";
  int32_t res1 = s21_sscanf(str, fstr, &a1, &b1);
  int32_t res2 = sscanf(str, fstr, &a2, &b2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
}
END_TEST

START_TEST(sscanf_perc5) {
  int32_t a1 = 0, a2 = 0;
  int32_t b1 = 0, b2 = 0;

  const char str[] = "%%123%888";
  const char fstr[] = "%%%%%d%%%d";
  int32_t res1 = s21_sscanf(str, fstr, &a1, &b1);
  int32_t res2 = sscanf(str, fstr, &a2, &b2);

  ck_assert_int_eq(res1, res2);
  ck_assert_int_eq(a1, a2);
  ck_assert_int_eq(b1, b2);
}
END_TEST

START_TEST(sscanf_mixed_ptrs2) {
  char *a1 = 0, *a2 = 0, *b1 = 0, *b2 = 0, *c1 = 0, *c2 = 0, *d1 = 0, *d2 = 0;

  const char str[] = "0x4 0x3 0x2 0x1";
  const char fstr[] = "%p %p %p %p";

  int32_t res1 = s21_sscanf(str, fstr, &a1, &b1, &c1, &d1);
  int32_t res2 = sscanf(str, fstr, &a2, &b2, &c2, &d2);

  ck_assert_int_eq(res1, res2);
  ck_assert_ptr_eq(a1, a2);
  ck_assert_ptr_eq(b1, b2);
  ck_assert_ptr_eq(c1, c2);
  ck_assert_ptr_eq(d1, d2);
}
END_TEST

START_TEST(sscanf_spec_i_hex_7) {
  char format[] = "%i %i %i %i";
  char str[] = "0xffffffff +0xffffffeab -0xFfFfffFf -0x39cdb3aa";
  unsigned int d1, d2;
  unsigned int q1, q2;
  unsigned int z1, z2;
  unsigned int w1, w2;

  int16_t res1 = s21_sscanf(str, format, &d1, &q1, &z1, &w1);
  int16_t res2 = sscanf(str, format, &d2, &q2, &z2, &w2);
  ck_assert_int_eq(res1, res2);
  ck_assert_uint_eq(d1, d2);
  ck_assert_uint_eq(q1, q2);
  ck_assert_uint_eq(z1, z2);
  ck_assert_uint_eq(w1, w2);
}
END_TEST

START_TEST(test_11_sscanf) {
  char s[20] = "-3267.5e3lalaley";
  int g = 0;
  char first[10] = {0};
  char format[10] = "%e %s";
  s21_sscanf(s, format, &g, first);
  char a[20] = "-3267.5e3lalaley";
  int m = 0;
  char second[10] = {0};
  char format2[10] = "%e %s";
  sscanf(a, format2, &m, second);
  ck_assert_int_eq(g, m);
  ck_assert_str_eq(first, second);
}
END_TEST

START_TEST(I_SPECIFIER_SHORTINT) {
  short int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  char *format = "%hi%hi%hi%hi";
  char *string = "8910237598 7198235 710987235 98275239857";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(I_SPECIFIER_LONGINT) {
  long int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  char *format = "%1hlli%10hlli%5hlli%3hlli";
  char *string = "-891 78 -1 +2";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  char a5 = 0, b5 = 0;
  format = "%li%li%c%li%li";
  string = "12345-12345-99099+123-3331020";
  res1 = s21_sscanf(string, format, &a1, &a2, &a5, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b5, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(a5, b5);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(I_SPECIFIER_INT) {
  int a1 = 0;
  int a2 = 0;
  int a3 = 0;
  int a4 = 0;
  int b1 = 0;
  int b2 = 0;
  int b3 = 0;
  int b4 = 0;
  char *format = "%i%i%i%i";
  char *string = "891 78 -1 +2";
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);

  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  format = "%3hlli%3hlli%3hlli%3hlli";
  string = "++1 --1 ++1 --1";
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(I_SPECIFIER_HEX) {
  char *format = "%i%i%i%i";
  char *string = "0x 0xFFFFFFFF 0xffffffff 123 125 999";
  int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);

  format = "%i%i%i%i";
  string = "0x99 125 042 335";
  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(I_SPECIFIER_SHORTHEX) {
  char *format = "%hi%hi%hi%hi";
  char *string = "0x 0xFFFFFFFF 0xffffffff 123 125 999";
  short int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);

  format = "%hi%hi%hi%hi";
  string = "0xabcdef 0xABCDEF 0x1 0x2";
  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

START_TEST(I_SPECIFIER_LONGHEX) {
  char *format = "%li%li%li%li";
  char *string = "0x 0xFFFFFFFF 0xffffffff 123 125 999";
  long int a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  int res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  int res2 = sscanf(string, format, &b1, &b2, &b3, &b4);

  format = "%li%li%li%li";
  string = "0x99 125 042 335";
  a1 = 0, a2 = 0, a3 = 0, a4 = 0, b1 = 0, b2 = 0, b3 = 0, b4 = 0;
  res1 = s21_sscanf(string, format, &a1, &a2, &a3, &a4);
  res2 = sscanf(string, format, &b1, &b2, &b3, &b4);
  ck_assert_int_eq(a1, b1);
  ck_assert_int_eq(a2, b2);
  ck_assert_int_eq(a3, b3);
  ck_assert_int_eq(a4, b4);
  ck_assert_int_eq(res1, res2);
}
END_TEST

Suite *s21_sscanf_suite() {
  Suite *s = suite_create("s21_sscanf");
  TCase *tc = tcase_create("sscanf");

  tcase_add_test(tc, s21_sscanf_c_test);
  tcase_add_test(tc, s21_sscanf_hd_test);
  tcase_add_test(tc, s21_sscanf_ld_test);
  tcase_add_test(tc, s21_sscanf_hu_test);
  tcase_add_test(tc, s21_sscanf_lu_test);
  tcase_add_test(tc, s21_sscanf_u_test);
  tcase_add_test(tc, sscanf_strings_mixed3);
  tcase_add_test(tc, sscanf_strings5);
  tcase_add_test(tc, sscanf_floats1);
  tcase_add_test(tc, sscanf_floats_sci1);
  tcase_add_test(tc, sscanf_buff3);
  tcase_add_test(tc, sscanf_perc5);
  tcase_add_test(tc, sscanf_mixed_ptrs2);
  tcase_add_test(tc, sscanf_spec_i_hex_7);
  tcase_add_test(tc, test_11_sscanf);
  tcase_add_test(tc, I_SPECIFIER_SHORTINT);
  tcase_add_test(tc, I_SPECIFIER_LONGINT);
  tcase_add_test(tc, I_SPECIFIER_INT);
  tcase_add_test(tc, I_SPECIFIER_HEX);
  tcase_add_test(tc, I_SPECIFIER_SHORTHEX);
  tcase_add_test(tc, I_SPECIFIER_LONGHEX);

  suite_add_tcase(s, tc);
  return s;
}