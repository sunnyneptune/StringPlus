#include "common_test.h"

static char orig_res[1000];
static char s21_res[1000];

static void common_test(int orig_count, int s21_count);

START_TEST(no_format_0) {
  common_test(sprintf(orig_res, "Some String"),
              s21_sprintf(s21_res, "Some String"));
}
END_TEST

START_TEST(c_format_single) {
  common_test(sprintf(orig_res, "prefix%csuffix", '_'),
              s21_sprintf(s21_res, "prefix%csuffix", '_'));
}
END_TEST

START_TEST(c_format_width_right) {
  common_test(sprintf(orig_res, "prefix%5c", '|'),
              s21_sprintf(s21_res, "prefix%5c", '|'));
}
END_TEST

START_TEST(c_format_width_left) {
  common_test(sprintf(orig_res, "%-5csuffix", '|'),
              s21_sprintf(s21_res, "%-5csuffix", '|'));
}
END_TEST

START_TEST(c_format_width_from_input) {
  common_test(sprintf(orig_res, "%-*csuffix", 5, '|'),
              s21_sprintf(s21_res, "%-*csuffix", 5, '|'));
}
END_TEST

START_TEST(c_format_multiple) {
  common_test(
      sprintf(orig_res, "1%-5c 2%*c 2%1c3 %-10cf", 'a', 3, '3', 'b', 'c'),
      s21_sprintf(s21_res, "1%-5c 2%*c 2%1c3 %-10cf", 'a', 3, '3', 'b', 'c'));
}
END_TEST

START_TEST(d_format_single_0) {
  common_test(sprintf(orig_res, "prefix%dsuffix", 102344),
              s21_sprintf(s21_res, "prefix%dsuffix", 102344));
}
END_TEST

START_TEST(d_format_single_1) {
  common_test(sprintf(orig_res, "prefix%dsuffix", 0),
              s21_sprintf(s21_res, "prefix%dsuffix", 0));
}
END_TEST

START_TEST(d_format_short) {
  common_test(sprintf(orig_res, "%hd", (short)65535),
              s21_sprintf(s21_res, "%hd", (short)65535));
}
END_TEST

START_TEST(d_format_char) {
  common_test(sprintf(orig_res, "%hhd", (char)255),
              s21_sprintf(s21_res, "%hhd", (char)255));
}
END_TEST

START_TEST(d_format_long) {
  common_test(sprintf(orig_res, "%ld", 9223372036854775807L),
              s21_sprintf(s21_res, "%ld", 9223372036854775807L));
}
END_TEST

START_TEST(d_format_long_long) {
  common_test(sprintf(orig_res, "%lld", 9223372036854775807LL),
              s21_sprintf(s21_res, "%lld", 9223372036854775807LL));
}
END_TEST

START_TEST(d_format_width_right_0) {
  common_test(sprintf(orig_res, "prefix%3d", -255),
              s21_sprintf(s21_res, "prefix%3d", -255));
}
END_TEST

START_TEST(d_format_zero_width) {
  common_test(sprintf(orig_res, "abc%05ddfc", 34),
              s21_sprintf(s21_res, "abc%05ddfc", 34));
}
END_TEST

START_TEST(d_format_zero_width_from_input) {
  common_test(sprintf(orig_res, "abc%0*ddfc", 5, 34),
              s21_sprintf(s21_res, "abc%0*ddfc", 5, 34));
}
END_TEST

START_TEST(d_format_offset_zero_width_0) {
  common_test(sprintf(orig_res, "abc%05ddfc", -34),
              s21_sprintf(s21_res, "abc%05ddfc", -34));
}
END_TEST

START_TEST(d_format_offset_zero_width_1) {
  common_test(sprintf(orig_res, "abc%+05ddfc", 34),
              s21_sprintf(s21_res, "abc%+05ddfc", 34));
}
END_TEST

START_TEST(d_format_width_right_1) {
  common_test(sprintf(orig_res, "prefix%5d", -255),
              s21_sprintf(s21_res, "prefix%5d", -255));
}
END_TEST

START_TEST(d_format_width_left_0) {
  common_test(sprintf(orig_res, "%-3dsuffix", -255),
              s21_sprintf(s21_res, "%-3dsuffix", -255));
}
END_TEST

START_TEST(d_format_width_left_1) {
  common_test(sprintf(orig_res, "%-5dsuffix", -255),
              s21_sprintf(s21_res, "%-5dsuffix", -255));
}
END_TEST

START_TEST(d_format_sign_space_0) {
  common_test(sprintf(orig_res, "% d", 255), s21_sprintf(s21_res, "% d", 255));
}
END_TEST

START_TEST(d_format_sign_space_1) {
  common_test(sprintf(orig_res, "% d", -255),
              s21_sprintf(s21_res, "% d", -255));
}
END_TEST

START_TEST(d_format_sign_plus_0) {
  common_test(sprintf(orig_res, "%+d", 255), s21_sprintf(s21_res, "%+d", 255));
}
END_TEST

START_TEST(d_format_sign_plus_1) {
  common_test(sprintf(orig_res, "%+d", 255), s21_sprintf(s21_res, "%+d", 255));
}
END_TEST

START_TEST(d_format_precision_0) {
  common_test(sprintf(orig_res, "%7.5d", -255),
              s21_sprintf(s21_res, "%7.5d", -255));
}
END_TEST

START_TEST(d_format_precision_from_input) {
  common_test(sprintf(orig_res, "%7.*d", 5, -255),
              s21_sprintf(s21_res, "%7.*d", 5, -255));
}
END_TEST

START_TEST(d_format_width_precision_from_input) {
  common_test(sprintf(orig_res, "%*.*d", 7, 5, -255),
              s21_sprintf(s21_res, "%*.*d", 7, 5, -255));
}
END_TEST

START_TEST(d_format_precision_1) {
  common_test(sprintf(orig_res, "%2.0d", -0),
              s21_sprintf(s21_res, "%2.0d", -0));
}
END_TEST

START_TEST(d_format_zero_precision) {
  common_test(sprintf(orig_res, "%2.d", -0), s21_sprintf(s21_res, "%2.d", -0));
}
END_TEST

START_TEST(d_format_multiple) {
  common_test(
      sprintf(orig_res, "1%2.0dbn%+-7hhdrt% -7hd", -0, (char)127, (short)1023),
      s21_sprintf(s21_res, "1%2.0dbn%+-7hhdrt% -7hd", -0, (char)127,
                  (short)1023));
}
END_TEST

START_TEST(u_format_single_0) {
  common_test(sprintf(orig_res, "prefix%usuffix", 102344),
              s21_sprintf(s21_res, "prefix%usuffix", 102344));
}
END_TEST

START_TEST(u_format_single_1) {
  common_test(sprintf(orig_res, "prefix%usuffix", 0),
              s21_sprintf(s21_res, "prefix%usuffix", 0));
}
END_TEST

START_TEST(u_format_short) {
  common_test(sprintf(orig_res, "%hu", (short)65534),
              s21_sprintf(s21_res, "%hu", (short)65534));
}
END_TEST

START_TEST(u_format_char) {
  common_test(sprintf(orig_res, "%hhu", (char)255),
              s21_sprintf(s21_res, "%hhu", (char)255));
}
END_TEST

START_TEST(u_format_long) {
  common_test(sprintf(orig_res, "%lu", 18446744073709551615UL),
              s21_sprintf(s21_res, "%lu", 18446744073709551615UL));
}
END_TEST

START_TEST(u_format_long_long) {
  common_test(sprintf(orig_res, "%llu", 18446744073709551615ULL),
              s21_sprintf(s21_res, "%llu", 18446744073709551615ULL));
}
END_TEST

START_TEST(u_format_width_right_0) {
  common_test(sprintf(orig_res, "prefix%3u", 255),
              s21_sprintf(s21_res, "prefix%3u", 255));
}
END_TEST

START_TEST(u_format_width_right_1) {
  common_test(sprintf(orig_res, "prefix%5u", 255),
              s21_sprintf(s21_res, "prefix%5u", 255));
}
END_TEST

START_TEST(u_format_width_left_0) {
  common_test(sprintf(orig_res, "%-3usuffix", 255),
              s21_sprintf(s21_res, "%-3usuffix", 255));
}
END_TEST

START_TEST(u_format_width_left_1) {
  common_test(sprintf(orig_res, "%-5usuffix", 255),
              s21_sprintf(s21_res, "%-5usuffix", 255));
}
END_TEST

START_TEST(u_format_zero_width_from_input) {
  common_test(sprintf(orig_res, "%0*usuffix", 5, 255),
              s21_sprintf(s21_res, "%0*usuffix", 5, 255));
}
END_TEST

START_TEST(u_format_precision_0) {
  common_test(sprintf(orig_res, "%7.5u", 255),
              s21_sprintf(s21_res, "%7.5u", 255));
}
END_TEST

START_TEST(u_format_precision_1) {
  common_test(sprintf(orig_res, "%2.0u", 0), s21_sprintf(s21_res, "%2.0u", 0));
}
END_TEST

START_TEST(u_format_precision_from_input) {
  common_test(sprintf(orig_res, "%7.*u", 5, 255),
              s21_sprintf(s21_res, "%7.*u", 5, 255));
}
END_TEST

START_TEST(u_format_width_precision_from_input) {
  common_test(sprintf(orig_res, "%*.*u", 7, 5, 255),
              s21_sprintf(s21_res, "%*.*u", 7, 5, 255));
}
END_TEST

START_TEST(u_format_multiple) {
  common_test(
      sprintf(orig_res, "1%2.0ubn%-7hhurt%-7hu", 0, (char)127, (short)1023),
      s21_sprintf(s21_res, "1%2.0ubn%-7hhurt%-7hu", 0, (char)127, (short)1023));
}
END_TEST

// FLOAT

START_TEST(f_format_single_0) {
  common_test(sprintf(orig_res, "prefix%fsuffix", 102344.764743645),
              s21_sprintf(s21_res, "prefix%fsuffix", 102344.764743645));
}
END_TEST

START_TEST(f_format_single_1) {
  common_test(sprintf(orig_res, "prefix%fsuffix", 0.0),
              s21_sprintf(s21_res, "prefix%fsuffix", 0.0));
}
END_TEST

START_TEST(f_format_long) {
  common_test(sprintf(orig_res, "prefix%fsuffix", 102344.764743645123),
              s21_sprintf(s21_res, "prefix%fsuffix", 102344.764743645123));
}
END_TEST

START_TEST(f_format_width_right_0) {
  common_test(sprintf(orig_res, "prefix%3f", -3.2),
              s21_sprintf(s21_res, "prefix%3f", -3.2));
}
END_TEST

START_TEST(f_format_width_right_1) {
  common_test(sprintf(orig_res, "prefix%5f", -3.2),
              s21_sprintf(s21_res, "prefix%5f", -3.2));
}
END_TEST

START_TEST(f_format_width_left_0) {
  common_test(sprintf(orig_res, "%-3fsuffix", -3.2),
              s21_sprintf(s21_res, "%-3fsuffix", -3.2));
}
END_TEST

START_TEST(f_format_width_left_1) {
  common_test(sprintf(orig_res, "%-5fsuffix", -3.2),
              s21_sprintf(s21_res, "%-5fsuffix", -3.2));
}
END_TEST

START_TEST(f_format_zero_width) {
  common_test(sprintf(orig_res, "abc%05fdfc", 2.3),
              s21_sprintf(s21_res, "abc%05fdfc", 2.3));
}
END_TEST

START_TEST(f_format_zero_width_from_input) {
  common_test(sprintf(orig_res, "abc%0*fdfc", 5, 2.3),
              s21_sprintf(s21_res, "abc%0*fdfc", 5, 2.3));
}
END_TEST

START_TEST(f_format_zero_width_offset_0) {
  common_test(sprintf(orig_res, "abc%05fdfc", -2.3),
              s21_sprintf(s21_res, "abc%05fdfc", -2.3));
}
END_TEST

START_TEST(f_format_zero_width_offset_1) {
  common_test(sprintf(orig_res, "abc%0+7fdfc", 2.3),
              s21_sprintf(s21_res, "abc%0+7fdfc", 2.3));
}
END_TEST

START_TEST(f_format_sign_space_0) {
  common_test(sprintf(orig_res, "% f", 3.2), s21_sprintf(s21_res, "% f", 3.2));
}
END_TEST

START_TEST(f_format_sign_space_1) {
  common_test(sprintf(orig_res, "% f", -3.2),
              s21_sprintf(s21_res, "% f", -3.2));
}
END_TEST

START_TEST(f_format_sign_plus_0) {
  common_test(sprintf(orig_res, "%+f", 3.2), s21_sprintf(s21_res, "%+f", 3.2));
}
END_TEST

START_TEST(f_format_sign_plus_1) {
  common_test(sprintf(orig_res, "%+f", -3.2),
              s21_sprintf(s21_res, "%+f", -3.2));
}
END_TEST

START_TEST(f_format_precision_0) {
  common_test(sprintf(orig_res, "%7.4f", -2.55345),
              s21_sprintf(s21_res, "%7.4f", -2.55345));
}
END_TEST

START_TEST(f_format_precision_1) {
  common_test(sprintf(orig_res, "%7.4f", -2.553451),
              s21_sprintf(s21_res, "%7.4f", -2.553451));
}
END_TEST

START_TEST(f_format_precision_from_input) {
  common_test(sprintf(orig_res, "%7.*f", 4, -2.55345),
              s21_sprintf(s21_res, "%7.*f", 4, -2.55345));
}
END_TEST

START_TEST(f_format_width_precision_from_input) {
  common_test(sprintf(orig_res, "%*.*f", 7, 4, -2.55345),
              s21_sprintf(s21_res, "%*.*f", 7, 4, -2.55345));
}
END_TEST

START_TEST(f_format_precision_2) {
  common_test(sprintf(orig_res, "%7.4f", -2.55355),
              s21_sprintf(s21_res, "%7.4f", -2.55355));
}
END_TEST

START_TEST(f_format_nan_0) {
  common_test(sprintf(orig_res, "%7f", NAN), s21_sprintf(s21_res, "%7f", NAN));
}
END_TEST

START_TEST(f_format_nan_3) {
  common_test(sprintf(orig_res, "% 7f", NAN),
              s21_sprintf(s21_res, "% 7f", NAN));
}
END_TEST

START_TEST(f_format_inf_0) {
  common_test(sprintf(orig_res, "%7f", INFINITY),
              s21_sprintf(s21_res, "%7f", INFINITY));
}
END_TEST

START_TEST(f_format_inf_1) {
  common_test(sprintf(orig_res, "%+7f", INFINITY),
              s21_sprintf(s21_res, "%+7f", INFINITY));
}
END_TEST

START_TEST(f_format_inf_2) {
  common_test(sprintf(orig_res, "% 7f", INFINITY),
              s21_sprintf(s21_res, "% 7f", INFINITY));
}
END_TEST

START_TEST(f_format_inf_3) {
  common_test(sprintf(orig_res, "% 7f", -INFINITY),
              s21_sprintf(s21_res, "% 7f", -INFINITY));
}
END_TEST

START_TEST(f_format_multiple) {
  common_test(sprintf(orig_res, "123% -17Lf 456%+-12.1f %9.1f, %*f",
                      124532562623543532.L, 4325.46, NAN, 2, -INFINITY),
              s21_sprintf(s21_res, "123% -17Lf 456%+-12.1f %9.1f, %*f",
                          124532562623543532.L, 4325.46, NAN, 2, -INFINITY));
}
END_TEST

START_TEST(s_format_0) {
  common_test(sprintf(orig_res, "prefix%ssuffix", "_fix_"),
              s21_sprintf(s21_res, "prefix%ssuffix", "_fix_"));
}
END_TEST

START_TEST(s_format_1) {
  common_test(sprintf(orig_res, "prefix%20s", "_fix_"),
              s21_sprintf(s21_res, "prefix%20s", "_fix_"));
}
END_TEST

START_TEST(s_format_2) {
  common_test(sprintf(orig_res, "%-20ssuffix", "_fix_"),
              s21_sprintf(s21_res, "%-20ssuffix", "_fix_"));
}
END_TEST

START_TEST(s_format_precision) {
  common_test(sprintf(orig_res, "%-20.4ssuffix", "_fix_"),
              s21_sprintf(s21_res, "%-20.4ssuffix", "_fix_"));
}
END_TEST

START_TEST(s_format_zero_precision) {
  common_test(sprintf(orig_res, "%-20.ssuffix", "_fix_"),
              s21_sprintf(s21_res, "%-20.ssuffix", "_fix_"));
}
END_TEST

START_TEST(e_format) {
  const char *format = "%e";
  common_test(sprintf(orig_res, format, 56000004.2),
              s21_sprintf(s21_res, format, 56000004.2));
}
END_TEST

START_TEST(e_format_frac) {
  const char *format = "%e";
  common_test(sprintf(orig_res, format, 0.0000646),
              s21_sprintf(s21_res, format, 0.0000646));
}
END_TEST

START_TEST(e_format_zero) {
  const char *format = "%e";
  common_test(sprintf(orig_res, format, 0.0),
              s21_sprintf(s21_res, format, 0.0));
}
END_TEST

START_TEST(e_format_frac_long) {
  const char *format = "%e";
  common_test(sprintf(orig_res, format, 0.000000000646),
              s21_sprintf(s21_res, format, 0.000000000646));
}
END_TEST

START_TEST(e_format_width) {
  const char *format = "%10e";
  common_test(sprintf(orig_res, format, 56000004.2),
              s21_sprintf(s21_res, format, 56000004.2));
}
END_TEST

START_TEST(e_format_precision) {
  const char *format = "%.1e";
  common_test(sprintf(orig_res, format, 0.0000646),
              s21_sprintf(s21_res, format, 0.0000646));
}
END_TEST

START_TEST(e_format_zero_precision) {
  const char *format = "%.e";
  common_test(sprintf(orig_res, format, 0.0000646),
              s21_sprintf(s21_res, format, 0.0000646));
}
END_TEST

START_TEST(e_format_zeroes_around) {
  const char *format = "%.7e";
  common_test(sprintf(orig_res, format, 0.000064606),
              s21_sprintf(s21_res, format, 0.000064606));
}
END_TEST

START_TEST(e_format_zero_exp) {
  const char *format = "%e";
  common_test(sprintf(orig_res, format, 1.0),
              s21_sprintf(s21_res, format, 1.0));
}
END_TEST

START_TEST(e_format_nan_big) {
  common_test(sprintf(orig_res, "% 7.3E", NAN),
              s21_sprintf(s21_res, "% 7.3E", NAN));
}
END_TEST

START_TEST(e_format_inf_big) {
  common_test(sprintf(orig_res, "%7.4E", INFINITY),
              s21_sprintf(s21_res, "%7.4E", INFINITY));
}
END_TEST

START_TEST(e_format_nan) {
  common_test(sprintf(orig_res, "% 7.3e", NAN),
              s21_sprintf(s21_res, "% 7.3e", NAN));
}
END_TEST

START_TEST(e_format_inf) {
  common_test(sprintf(orig_res, "%7.4e", INFINITY),
              s21_sprintf(s21_res, "%7.4e", INFINITY));
}
END_TEST

START_TEST(common) {
  common_test(sprintf(orig_res, "%-20ssuffix%-5hhu - % .10f, %4.0d", "_fix_",
                      (unsigned char)255, 12.3453235654956, 0),
              s21_sprintf(s21_res, "%-20ssuffix%-5hhu - % .10f, %4.0d", "_fix_",
                          (unsigned char)255, 12.3453235654956, 0));
}
END_TEST

START_TEST(o_test_1) {
  common_test(sprintf(orig_res, "%osuffix", 99372),
              s21_sprintf(s21_res, "%osuffix", 99372));
}
END_TEST

START_TEST(o_test_2) {
  common_test(sprintf(orig_res, "prefix%osuffix", 01),
              s21_sprintf(s21_res, "prefix%osuffix", 01));
}
END_TEST

START_TEST(o_test_width_presition) {
  common_test(
      sprintf(orig_res, "%o %o %-5.20o %.10o", 98763, 98763, 98763, 98763),
      s21_sprintf(s21_res, "%o %o %-5.20o %.10o", 98763, 98763, 98763, 98763));
}
END_TEST

START_TEST(o_test_h_l_length) {
  common_test(sprintf(orig_res, "%lo %o %-.10o", 0x46587651UL, 0X65, 99),
              s21_sprintf(s21_res, "%lo %ho %-.10o", 0x46587651UL, 0X65, 99));
}
END_TEST

START_TEST(x_test_presicion_flags_0) {
  common_test(sprintf(orig_res, "%-20x %.3x %7x", 0x2ab, 0XfffF, 0),
              s21_sprintf(s21_res, "%-20x %.3x %7x", 0x2ab, 0XfffF, 0));
}
END_TEST

START_TEST(X_test_presicion_flags_1) {
  common_test(sprintf(orig_res, "%.9X %-.20X %X", 1678, 9876, 0111),
              s21_sprintf(s21_res, "%.9X %-.20X %X", 1678, 9876, 0111));
}
END_TEST

START_TEST(x_zero_precision) {
  const unsigned int a1 = 1678;
  const char *format = "%.X";
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(X_test_width_length) {
  common_test(sprintf(orig_res, "%7lX %20X", 0x4567affffff, 0xfff),
              s21_sprintf(s21_res, "%7lX %20hX", 0x4567affffff, 0xfff));
}
END_TEST

START_TEST(p_test_2) {
  int x = 3;
  common_test(sprintf(orig_res, "%20p", &x), s21_sprintf(s21_res, "%20p", &x));
}
END_TEST

START_TEST(sharp_o_test) {
  common_test(sprintf(orig_res, "%#20o %#.20o %#o", 044312, 0321543, 0664),
              s21_sprintf(s21_res, "%#20o %#.20o %#ho", 044312, 0321543, 0664));
}
END_TEST

START_TEST(sharp_x_test) {
  common_test(sprintf(orig_res, "%#20x %#.20x %#x", 044312, 0321543, 0664),
              s21_sprintf(s21_res, "%#20x %#.20x %#hx", 044312, 0321543, 0664));
}
END_TEST

START_TEST(sharp_X_test) {
  common_test(sprintf(orig_res, "%#20X %#.20X %#X", 044312, 0321543, 0xff),
              s21_sprintf(s21_res, "%#20X %#.20X %#hX", 044312, 0321543, 0xff));
}
END_TEST

START_TEST(sharp_f_noneed) {
  const char *format = "%#16.4Lf";
  const long double a1 = 12453.5362356732L;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_f_int_precision) {
  const char *format = "%0#8.4f";
  const double a1 = 12453.0;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_f_int_noprecision) {
  const char *format = "%-#8.f";
  const double a1 = 12453.0;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_e_noneed) {
  const char *format = "%0#16.4e";
  const double a1 = 12453.5362356732L;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_E_precision) {
  const char *format = "%#8.4E";
  const double a1 = 12453.0;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_E_noprecision) {
  const char *format = "%0#8.0E";
  const double a1 = 12453.0;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_g_dec_plus) {
  const char *format = "%#10.11g";
  const double a1 = 123456.0789;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_g_dec) {
  const char *format = "%#12.6g";
  const double a1 = 0.00053556;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_G_sci) {
  const char *format = "%-#8G";
  const double a1 = 0.00005355;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_G_sci_plus_0) {
  const char *format = "%0#8.2G";
  const double a1 = 10040.534;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_G_sci_plus_1) {
  const char *format = "%#.1G";
  const double a1 = 10040.0534;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(sharp_G_sci_zeroes_around) {
  const char *format = "%#.4G";
  const double a1 = 10400.05;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_sci) {
  const char *format = "%g";
  const double a1 = 0.0000545;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_sci_precision) {
  const char *format = "%.1g";
  const double a1 = 0.0000545;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_sci_precision_round) {
  const char *format = "%.2G";
  const double a1 = 0.0000545;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_sci_plus) {
  const char *format = "%.4G";
  const double a1 = 10000.04663;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_dec) {
  const char *format = "%.7g";
  const double a1 = 0.000342523623;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_dec_width) {
  const char *format = "%13.7g";
  const double a1 = 0.000342523623;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_dec_width_left) {
  const char *format = "%-13.7g";
  const double a1 = 0.000342523623;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_dec_plus) {
  const char *format = "%.7g";
  const double a1 = 100353.0463;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

START_TEST(g_zero) {
  const char *format = "%g";
  const double a1 = 0.0;
  common_test(sprintf(orig_res, format, a1), s21_sprintf(s21_res, format, a1));
}
END_TEST

Suite *s21_sprintf_suite() {
  Suite *s = suite_create("s21_sprintf");

  TCase *tc_no = tcase_create("NO FORMAT");
  tcase_add_test(tc_no, no_format_0);
  suite_add_tcase(s, tc_no);

  TCase *tc_c = tcase_create("C");
  tcase_add_test(tc_c, c_format_single);
  tcase_add_test(tc_c, c_format_width_right);
  tcase_add_test(tc_c, c_format_width_left);
  tcase_add_test(tc_c, c_format_width_from_input);
  tcase_add_test(tc_c, c_format_multiple);
  suite_add_tcase(s, tc_c);

  TCase *tc_d = tcase_create("D");
  tcase_add_test(tc_d, d_format_single_0);
  tcase_add_test(tc_d, d_format_single_1);
  tcase_add_test(tc_d, d_format_short);
  tcase_add_test(tc_d, d_format_char);
  tcase_add_test(tc_d, d_format_long);
  tcase_add_test(tc_d, d_format_long_long);
  tcase_add_test(tc_d, d_format_width_left_0);
  tcase_add_test(tc_d, d_format_width_left_1);
  tcase_add_test(tc_d, d_format_width_right_0);
  tcase_add_test(tc_d, d_format_width_right_1);
  tcase_add_test(tc_d, d_format_zero_width);
  tcase_add_test(tc_d, d_format_zero_width_from_input);
  tcase_add_test(tc_d, d_format_offset_zero_width_0);
  tcase_add_test(tc_d, d_format_offset_zero_width_1);
  tcase_add_test(tc_d, d_format_sign_space_0);
  tcase_add_test(tc_d, d_format_sign_space_1);
  tcase_add_test(tc_d, d_format_sign_plus_0);
  tcase_add_test(tc_d, d_format_sign_plus_1);
  tcase_add_test(tc_d, d_format_precision_0);
  tcase_add_test(tc_d, d_format_precision_1);
  tcase_add_test(tc_d, d_format_zero_precision);
  tcase_add_test(tc_d, d_format_precision_from_input);
  tcase_add_test(tc_d, d_format_width_precision_from_input);
  tcase_add_test(tc_d, d_format_multiple);
  suite_add_tcase(s, tc_d);

  TCase *tc_u = tcase_create("U");
  tcase_add_test(tc_u, u_format_single_0);
  tcase_add_test(tc_u, u_format_single_1);
  tcase_add_test(tc_u, u_format_short);
  tcase_add_test(tc_u, u_format_char);
  tcase_add_test(tc_u, u_format_long);
  tcase_add_test(tc_u, u_format_long_long);
  tcase_add_test(tc_u, u_format_width_left_0);
  tcase_add_test(tc_u, u_format_width_left_1);
  tcase_add_test(tc_u, u_format_width_right_0);
  tcase_add_test(tc_u, u_format_width_right_1);
  tcase_add_test(tc_u, u_format_zero_width_from_input);
  tcase_add_test(tc_u, u_format_precision_0);
  tcase_add_test(tc_u, u_format_precision_1);
  tcase_add_test(tc_u, u_format_precision_from_input);
  tcase_add_test(tc_u, u_format_width_precision_from_input);
  tcase_add_test(tc_u, u_format_multiple);
  suite_add_tcase(s, tc_u);

  TCase *tc_f = tcase_create("F");
  tcase_add_test(tc_f, f_format_single_0);
  tcase_add_test(tc_f, f_format_single_1);
  tcase_add_test(tc_f, f_format_long);
  tcase_add_test(tc_f, f_format_width_right_0);
  tcase_add_test(tc_f, f_format_width_right_1);
  tcase_add_test(tc_f, f_format_width_left_0);
  tcase_add_test(tc_f, f_format_width_left_1);
  tcase_add_test(tc_f, f_format_zero_width);
  tcase_add_test(tc_f, f_format_zero_width_from_input);
  tcase_add_test(tc_f, f_format_zero_width_offset_0);
  tcase_add_test(tc_f, f_format_zero_width_offset_1);
  tcase_add_test(tc_f, f_format_sign_space_0);
  tcase_add_test(tc_f, f_format_sign_space_1);
  tcase_add_test(tc_f, f_format_sign_plus_0);
  tcase_add_test(tc_f, f_format_sign_plus_1);
  tcase_add_test(tc_f, f_format_precision_0);
  tcase_add_test(tc_f, f_format_precision_1);
  tcase_add_test(tc_f, f_format_precision_2);
  tcase_add_test(tc_f, f_format_precision_from_input);
  tcase_add_test(tc_f, f_format_width_precision_from_input);
  tcase_add_test(tc_f, f_format_nan_0);
  tcase_add_test(tc_f, f_format_nan_3);
  tcase_add_test(tc_f, f_format_inf_0);
  tcase_add_test(tc_f, f_format_inf_1);
  tcase_add_test(tc_f, f_format_inf_2);
  tcase_add_test(tc_f, f_format_inf_3);
  tcase_add_test(tc_f, f_format_multiple);
  suite_add_tcase(s, tc_f);

  TCase *tc_s = tcase_create("S");
  tcase_add_test(tc_s, s_format_0);
  tcase_add_test(tc_s, s_format_1);
  tcase_add_test(tc_s, s_format_2);
  tcase_add_test(tc_s, s_format_precision);
  tcase_add_test(tc_s, s_format_zero_precision);
  suite_add_tcase(s, tc_s);

  TCase *tc_e = tcase_create("E");
  tcase_add_test(tc_e, e_format);
  tcase_add_test(tc_e, e_format_frac);
  tcase_add_test(tc_e, e_format_zero);
  tcase_add_test(tc_e, e_format_frac_long);
  tcase_add_test(tc_e, e_format_width);
  tcase_add_test(tc_e, e_format_precision);
  tcase_add_test(tc_e, e_format_zero_precision);
  tcase_add_test(tc_e, e_format_zero_exp);
  tcase_add_test(tc_e, e_format_nan_big);
  tcase_add_test(tc_e, e_format_inf_big);
  tcase_add_test(tc_e, e_format_nan);
  tcase_add_test(tc_e, e_format_inf);
  tcase_add_test(tc_e, e_format_zeroes_around);
  suite_add_tcase(s, tc_e);

  TCase *tc_o = tcase_create("O");
  tcase_add_test(tc_o, o_test_1);
  tcase_add_test(tc_o, o_test_2);
  tcase_add_test(tc_o, o_test_width_presition);
  tcase_add_test(tc_o, o_test_h_l_length);
  suite_add_tcase(s, tc_o);

  TCase *tc_x = tcase_create("x");
  tcase_add_test(tc_x, x_test_presicion_flags_0);
  tcase_add_test(tc_x, X_test_presicion_flags_1);
  tcase_add_test(tc_x, x_zero_precision);
  suite_add_tcase(s, tc_x);

  TCase *tc_X = tcase_create("X");
  tcase_add_test(tc_X, X_test_presicion_flags_1);
  tcase_add_test(tc_X, X_test_width_length);
  suite_add_tcase(s, tc_X);

  TCase *tc_p = tcase_create("p");
  tcase_add_test(tc_p, p_test_2);
  suite_add_tcase(s, tc_p);

  TCase *tc_sharp = tcase_create("SHARP");
  tcase_add_test(tc_sharp, sharp_o_test);
  tcase_add_test(tc_sharp, sharp_x_test);
  tcase_add_test(tc_sharp, sharp_X_test);
  tcase_add_test(tc_sharp, sharp_f_noneed);
  tcase_add_test(tc_sharp, sharp_f_int_precision);
  tcase_add_test(tc_sharp, sharp_f_int_noprecision);
  tcase_add_test(tc_sharp, sharp_e_noneed);
  tcase_add_test(tc_sharp, sharp_E_precision);
  tcase_add_test(tc_sharp, sharp_E_noprecision);
  tcase_add_test(tc_sharp, sharp_g_dec_plus);
  tcase_add_test(tc_sharp, sharp_g_dec);
  tcase_add_test(tc_sharp, sharp_G_sci);
  tcase_add_test(tc_sharp, sharp_G_sci_zeroes_around);
  tcase_add_test(tc_sharp, sharp_G_sci_plus_0);
  tcase_add_test(tc_sharp, sharp_G_sci_plus_1);
  suite_add_tcase(s, tc_sharp);
  //===============================================================================
  TCase *tc_g = tcase_create("g");
  tcase_add_test(tc_g, g_sci);
  tcase_add_test(tc_g, g_sci_precision);
  tcase_add_test(tc_g, g_sci_precision_round);
  tcase_add_test(tc_g, g_sci_plus);
  tcase_add_test(tc_g, g_sci_plus);
  tcase_add_test(tc_g, g_dec);
  tcase_add_test(tc_g, g_dec_width);
  tcase_add_test(tc_g, g_dec_width_left);
  tcase_add_test(tc_g, g_dec_plus);
  tcase_add_test(tc_g, g_zero);
  suite_add_tcase(s, tc_g);

  TCase *tc_common = tcase_create("COMMON");
  tcase_add_test(tc_common, common);
  suite_add_tcase(s, tc_common);

  return s;
}

static void common_test(int orig_count, int s21_count) {
  ck_assert(orig_count == s21_count);
  ck_assert_str_eq(orig_res, s21_res);
}
