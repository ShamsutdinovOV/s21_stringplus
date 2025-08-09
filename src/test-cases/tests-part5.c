#include <check.h>
#include <string.h>

#include "../s21_string.h"

// s21_to_upper
START_TEST(test_all_lower_u) {
  const char *test = "abcdefghijklmnopqrstuvwxyz";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  free(res);
}
END_TEST

START_TEST(test_all_upper_u) {
  const char *test = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  free(res);
}
END_TEST

START_TEST(test_mix_u) {
  const char *test = "aBcDeFgHiJkLmNoPqRsTuVwXyZ";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "ABCDEFGHIJKLMNOPQRSTUVWXYZ");
  free(res);
}
END_TEST

START_TEST(test_empty) {
  const char *test = "";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_null) {
  const char *test = s21_NULL;
  char *res = s21_to_upper(test);
  ck_assert_ptr_null(res);
  free(res);
}
END_TEST

START_TEST(test_special_char) {
  const char *test = "!\"#$\%&'()*+,-./:;<=>?@[]^_`|}~";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "!\"#$\%&'()*+,-./:;<=>?@[]^_`|}~");
  free(res);
}
END_TEST

START_TEST(test_numbers) {
  const char *test = "0123456789";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "0123456789");
  free(res);
}
END_TEST

START_TEST(test_ext_limits) {
  const char *test = "`{";
  char *res = s21_to_upper(test);
  ck_assert_str_eq(res, "`{");
  free(res);
}
END_TEST

// s21_to_lower
START_TEST(test_all_upper_l) {
  const char *test = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
  char *res = s21_to_lower(test);
  ck_assert_str_eq(res, "abcdefghijklmnopqrstuvwxyz");
  free(res);
}
END_TEST

START_TEST(test_all_lower_l) {
  const char *test = "abcdefghijklmnopqrstuvwxyz";
  char *res = s21_to_lower(test);
  ck_assert_str_eq(res, "abcdefghijklmnopqrstuvwxyz");
  free(res);
}
END_TEST

START_TEST(test_mix_l) {
  const char *test = "aBcDeFgHiJkLmNoPqRsTuVwXyZ";
  char *res = s21_to_lower(test);
  ck_assert_str_eq(res, "abcdefghijklmnopqrstuvwxyz");
  free(res);
}
END_TEST

// s21_insert
START_TEST(test_insert_end) {
  const char *str1 = "aBcDe";
  const char *str2 = "FgHiJ";
  char *res = s21_insert(str1, str2, 5);
  ck_assert_str_eq(res, "aBcDeFgHiJ");
  free(res);
}
END_TEST

START_TEST(test_insert_start) {
  const char *str1 = "aBcDe";
  const char *str2 = "FgHiJ";
  char *res = s21_insert(str1, str2, 0);
  ck_assert_str_eq(res, "FgHiJaBcDe");
  free(res);
}
END_TEST

START_TEST(test_insert_middle) {
  const char *str1 = "aBcDe";
  const char *str2 = "FgHiJ";
  char *res = s21_insert(str1, str2, 2);
  ck_assert_str_eq(res, "aBFgHiJcDe");
  free(res);
}
END_TEST

START_TEST(test_insert_empty_empty) {
  const char *str1 = "";
  const char *str2 = "";
  char *res = s21_insert(str1, str2, 0);
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_insert_empty_noempty) {
  const char *str1 = "";
  const char *str2 = "aaa";
  char *res = s21_insert(str1, str2, 0);
  ck_assert_str_eq(res, "aaa");
  free(res);
}
END_TEST

START_TEST(test_insert_null) {
  const char *str1 = "Hleb";
  const char *str2 = "vkusni";
  char *res = s21_insert(str1, str2, 7);
  ck_assert_ptr_null(res);
  free(res);
}
END_TEST

// s21_trim
START_TEST(test_trim_char) {
  const char *str1 = "aBcDeaaa";
  const char *trim_chars = "a";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_str_eq(res, "BcDe");
  free(res);
}
END_TEST

START_TEST(test_trim_space) {
  const char *str1 = "   BcDeaaa ";
  const char *trim_chars = " ";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_str_eq(res, "BcDeaaa");
  free(res);
}
END_TEST

START_TEST(test_trim_many_char) {
  const char *str1 = "!@#$BcDeaaa&^*!!!@";
  const char *trim_chars = "!@";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_str_eq(res, "#$BcDeaaa&^*");
  free(res);
}
END_TEST

START_TEST(test_trim_empty_str) {
  const char *str1 = "";
  const char *trim_chars = "@";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_trim_empty_char) {
  const char *str1 = "nnnnn";
  const char *trim_chars = "";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_str_eq(res, "nnnnn");
  free(res);
}
END_TEST

START_TEST(test_trim_only_trim) {
  const char *str1 = "ggggg";
  const char *trim_chars = "g";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_str_eq(res, "");
  free(res);
}
END_TEST

START_TEST(test_trim_null) {
  const char *str1 = s21_NULL;
  const char *trim_chars = "ftftf";
  char *res = s21_trim(str1, trim_chars);
  ck_assert_ptr_null(res);
  free(res);
}
END_TEST

void add_upperlower_tests(TCase *tc) {
  tcase_add_test(tc, test_empty);
  tcase_add_test(tc, test_null);
  tcase_add_test(tc, test_special_char);
  tcase_add_test(tc, test_numbers);
  tcase_add_test(tc, test_ext_limits);
}

Suite *part5_test_suite(void) {
  Suite *s = suite_create("Strings Part5");

  TCase *tc_upper, *tc_lower, *tc_insert, *tc_trim;
  tc_upper = tcase_create("Upper");
  tcase_add_test(tc_upper, test_all_lower_u);
  tcase_add_test(tc_upper, test_all_upper_u);
  tcase_add_test(tc_upper, test_mix_u);
  add_upperlower_tests(tc_upper);
  suite_add_tcase(s, tc_upper);

  tc_lower = tcase_create("Lower");
  tcase_add_test(tc_lower, test_all_lower_l);
  tcase_add_test(tc_lower, test_all_upper_l);
  tcase_add_test(tc_lower, test_mix_l);
  add_upperlower_tests(tc_lower);
  suite_add_tcase(s, tc_lower);

  tc_insert = tcase_create("Insert");
  tcase_add_test(tc_insert, test_insert_end);
  tcase_add_test(tc_insert, test_insert_start);
  tcase_add_test(tc_insert, test_insert_middle);
  tcase_add_test(tc_insert, test_insert_empty_empty);
  tcase_add_test(tc_insert, test_insert_empty_noempty);
  tcase_add_test(tc_insert, test_insert_null);
  suite_add_tcase(s, tc_insert);

  tc_trim = tcase_create("Trim");
  tcase_add_test(tc_trim, test_trim_char);
  tcase_add_test(tc_trim, test_trim_space);
  tcase_add_test(tc_trim, test_trim_many_char);
  tcase_add_test(tc_trim, test_trim_empty_str);
  tcase_add_test(tc_trim, test_trim_empty_char);
  tcase_add_test(tc_trim, test_trim_only_trim);
  tcase_add_test(tc_trim, test_trim_null);
  suite_add_tcase(s, tc_trim);

  return s;
}
