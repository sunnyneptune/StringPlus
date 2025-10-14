#include "common_test.h"

START_TEST(trim_space) {
  char src[] = " abCdfgdsabBCba  ";
  char charToTrim[] = " ";
  char *res1 = s21_trim(src, charToTrim);
  char res2[] = "abCdfgdsabBCba";
  ck_assert_str_eq(res1, res2);
}
END_TEST

START_TEST(trim_chars) {
  char src[] = "abCdfgdsabBCba";
  char charsToTrim[] = "abC";
  char *res1 = s21_trim(src, charsToTrim);
  char res2[] = "dfgdsabB";
  ck_assert_str_eq(res1, res2);
}
END_TEST

START_TEST(trim_char) {
  char src[] = "aaACdfgdsabAaa";
  char charToTrim[] = "a";
  char *res1 = s21_trim(src, charToTrim);
  char res2[] = "ACdfgdsabA";
  ck_assert_str_eq(res1, res2);
}
END_TEST

START_TEST(no_trim) {
  char src[] = "aaACdfgdsabAaa";
  char charToTrim[] = "b";
  char *res1 = s21_trim(src, charToTrim);
  char res2[] = "aaACdfgdsabAaa";
  ck_assert_str_eq(res1, res2);
}
END_TEST

START_TEST(end_in_midle) {
  char src[] = "aaACdfg\0dsabAaa";
  char charToTrim[] = "agf";
  char *res1 = s21_trim(src, charToTrim);
  char res2[] = "ACd";
  ck_assert_str_eq(res1, res2);
}
END_TEST

START_TEST(test_trim_1) {
  char s1[30] = "-?hello, world!";
  char s3[] = "!?-";
  char s4[] = "hello, world";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_2) {
  char s1[30] = "";
  char s3[] = "";
  char *s4 = "";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_3) {
  char *s1 = S21_NULL;
  char s3[] = "";
  char *s4 = S21_NULL;
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_4) {
  char s1[30] = "!!!abcdefghij!?!";
  char s3[] = "!?";
  char s4[] = "abcdefghij";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_5) {
  char s1[30] = "abc";
  char s3[] = "333";
  char *s4 = "abc";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_6) {
  char s1[30] = "hello, world!";
  char s3[] = "?!";
  char *s4 = "hello, world";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_7) {
  char *s1 = S21_NULL;
  char *s3 = S21_NULL;
  char *s4 = S21_NULL;
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_8) {
  char s1[30] = "";
  char s3[] = "";
  char s4[] = "";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_9) {
  char s1[] = " wtf ";
  char *s3 = S21_NULL;
  char *s4 = "wtf";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_10) {
  char s1[] = " wtf ";
  char *s3 = "";
  char *s4 = " wtf ";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_11) {
  char s1[30] = "       hello, world!  ";
  char s3[] = " ";
  char *s4 = "hello, world!";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_12) {
  char s1[30] = "we will we will rock ya    ";
  char *s3 = S21_NULL;
  char *s4 = "we will we will rock ya";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

START_TEST(test_trim_13) {
  char s1[30] = "we will we will rock ya    ";
  char s3[] = " ";
  char *s4 = "we will we will rock ya";
  char *s2 = s21_trim(s1, s3);
  ck_assert_pstr_eq(s4, s2);
  if (s2) free(s2);
}
END_TEST

Suite *s21_trim_suite() {
  Suite *s = suite_create("s21_trim");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test_trim_1);
  tcase_add_test(tc_core, test_trim_2);
  tcase_add_test(tc_core, test_trim_3);
  tcase_add_test(tc_core, test_trim_4);
  tcase_add_test(tc_core, test_trim_5);
  tcase_add_test(tc_core, test_trim_6);
  tcase_add_test(tc_core, test_trim_7);
  tcase_add_test(tc_core, test_trim_8);
  tcase_add_test(tc_core, test_trim_9);
  tcase_add_test(tc_core, test_trim_10);
  tcase_add_test(tc_core, test_trim_11);
  tcase_add_test(tc_core, test_trim_12);
  tcase_add_test(tc_core, test_trim_13);

  tcase_add_test(tc_core, trim_space);
  tcase_add_test(tc_core, trim_chars);
  tcase_add_test(tc_core, trim_char);
  tcase_add_test(tc_core, no_trim);
  tcase_add_test(tc_core, end_in_midle);
  suite_add_tcase(s, tc_core);

  return s;
}
