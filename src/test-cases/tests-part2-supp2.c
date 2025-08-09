#include <check.h>
#include <float.h>
#include <limits.h>
#include <stdlib.h>
#include <string.h>

#include "../s21_sprintf.h"

// s21_int_to_str
START_TEST(test_part22_positive_number) {
  char *res = s21_int_to_str(123456789);
  char original[20];
  sprintf(original, "%d", 123456789);
  ck_assert_str_eq(res, original);
  free(res);
}
END_TEST

START_TEST(test_part22_max_number) {
  char *res = s21_int_to_str(INT_MAX);
  char original[20];
  sprintf(original, "%d", INT_MAX);
  ck_assert_str_eq(res, original);
  free(res);
}
END_TEST

START_TEST(test_part22_min_number) {
  char *res = s21_int_to_str(1);
  char original[20];
  sprintf(original, "%d", 1);
  ck_assert_str_eq(res, original);
  free(res);
}
END_TEST

// s21_float_to_str
START_TEST(test_part22_float_number) {
  char *res = s21_float_to_str(123.456789, 6);
  char original[20];
  sprintf(original, "%f", 123.456789);
  ck_assert_str_eq(res, original);
  free(res);
}
END_TEST

START_TEST(test_part22_max_float_number) {
  char *res = s21_float_to_str(FLT_MAX, 6);
  char original[50];
  sprintf(original, "%.6f", FLT_MAX);
  ck_assert_str_eq(res, original);
  free(res);
}
END_TEST

START_TEST(test_part22_min_float_number) {
  char *res = s21_float_to_str(FLT_MIN, 6);
  char original[50];
  sprintf(original, "%.6f", FLT_MIN);
  ck_assert_str_eq(res, original);
  free(res);
}
END_TEST

// s21_str_to_int
START_TEST(test_part22_positive_str) {
  s21_size_t res = s21_str_to_int("123456789");
  ck_assert_int_eq(res, 123456789);
}
END_TEST

START_TEST(test_part22_max_str) {
  s21_size_t res = s21_str_to_int("2147483647");
  ck_assert_int_eq(res, INT_MAX);
}
END_TEST

START_TEST(test_part22_min_str) {
  s21_size_t res = s21_str_to_int("0");
  ck_assert_int_eq(res, 0);
}
END_TEST

// s21_str_found_len
START_TEST(test_part22_str) {
  s21_size_t res = s21_str_found_len("1234", "123456789");
  ck_assert_int_eq(res, 4);
}
END_TEST

START_TEST(test_part22_null) {
  s21_size_t res = s21_str_found_len(s21_NULL, "123456789");
  ck_assert_int_eq(res, 0);
  s21_size_t res1 = s21_str_found_len("123456789", s21_NULL);
  ck_assert_int_eq(res1, 9);
}
END_TEST

START_TEST(test_part22_empty) {
  s21_size_t res = s21_str_found_len("", "123456789");
  ck_assert_int_eq(res, 0);
  s21_size_t res1 = s21_str_found_len("1234", "");
  ck_assert_int_eq(res1, 0);
  s21_size_t res2 = s21_str_found_len("", "");
  ck_assert_int_eq(res2, 0);
}
END_TEST

START_TEST(test_part22_no_in_str) {
  s21_size_t res = s21_str_found_len("1234", "56789");
  ck_assert_int_eq(res, 0);
}
END_TEST

// s21_new_str_char
START_TEST(test_part22_str_normal) {
  char *res = s21_new_str_char('g', 10);
  ck_assert_str_eq(res, "gggggggggg");
  free(res);
}
END_TEST

START_TEST(test_part22_str_empty) {
  char *res = s21_new_str_char('j', 0);
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_part22_str_zero) {
  char *res = s21_new_str_char('s', 10);
  ck_assert_int_eq(res[10], '\0');
  free(res);
}
END_TEST

Suite *part2_supp2_test_suite(void) {
  Suite *s = suite_create("Strings Part2.2 Support funcions");

  TCase *tc_int_to_str, *tc_float_to_str, *tc_str_to_int, *tc_str_found_len,
      *tc_new_str_char;
  tc_int_to_str = tcase_create("Int_to_str");
  tcase_add_test(tc_int_to_str, test_part22_positive_number);
  tcase_add_test(tc_int_to_str, test_part22_max_number);
  tcase_add_test(tc_int_to_str, test_part22_min_number);
  suite_add_tcase(s, tc_int_to_str);

  tc_float_to_str = tcase_create("Float_to_str");
  tcase_add_test(tc_float_to_str, test_part22_float_number);
  tcase_add_test(tc_float_to_str, test_part22_max_float_number);
  tcase_add_test(tc_float_to_str, test_part22_min_float_number);
  suite_add_tcase(s, tc_float_to_str);

  tc_str_to_int = tcase_create("Str_to_int");
  tcase_add_test(tc_str_to_int, test_part22_positive_str);
  tcase_add_test(tc_str_to_int, test_part22_max_str);
  tcase_add_test(tc_str_to_int, test_part22_min_str);
  suite_add_tcase(s, tc_str_to_int);

  tc_str_found_len = tcase_create("Str_found_len");
  tcase_add_test(tc_str_found_len, test_part22_str);
  tcase_add_test(tc_str_found_len, test_part22_null);
  tcase_add_test(tc_str_found_len, test_part22_empty);
  tcase_add_test(tc_str_found_len, test_part22_no_in_str);
  suite_add_tcase(s, tc_str_found_len);

  tc_new_str_char = tcase_create("New_str_char");
  tcase_add_test(tc_new_str_char, test_part22_str_normal);
  tcase_add_test(tc_new_str_char, test_part22_str_empty);
  tcase_add_test(tc_new_str_char, test_part22_str_zero);
  suite_add_tcase(s, tc_new_str_char);

  return s;
}
