#include <check.h>
#include <string.h>

#include "../s21_sprintf.h"

/*s21_prep_format_node*/
START_TEST(test_part21_prep_format) {
  struct s21_format_node test;
  s21_prep_format_node(&test);
  ck_assert_int_eq(test.flag_minus, 0);
  ck_assert_int_eq(test.flag_plus, 0);
  ck_assert_int_eq(test.flag_space, 0);
  ck_assert_int_eq(test.flag_width, 0);
  ck_assert_int_eq(test.width, 0);
  ck_assert_int_eq(test.flag_accuracy, 0);
  ck_assert_int_eq(test.accuracy, 0);
  ck_assert_int_eq(test.len_h, 0);
  ck_assert_int_eq(test.len_l, 0);
  ck_assert_int_eq(test.spec, 0);
}
END_TEST

/*s21_find_format_errors*/
START_TEST(test_part21_find_format_errors) {
  struct s21_format_node test;
  s21_prep_format_node(&test);
  ck_assert_int_eq(s21_find_format_errors(&test), 0);
  test.spec = 1;
  ck_assert_int_eq(s21_find_format_errors(&test), 1);
  test.spec = 2;
  ck_assert_int_eq(s21_find_format_errors(&test), 1);
  ck_assert_int_eq(test.accuracy, 1);
  test.spec = 3;
  ck_assert_int_eq(s21_find_format_errors(&test), 1);
  ck_assert_int_eq(test.accuracy, 6);
  test.spec = 5;
  ck_assert_int_eq(s21_find_format_errors(&test), 1);
  ck_assert_int_eq(test.accuracy, 1);
}
END_TEST

/*s21_parse_str_to_int*/
START_TEST(test_part21_parse_str_to_int) {
  char *str1 = "qwerty123456789qwerty";
  s21_size_t start = 6;
  s21_size_t result = 0;
  ck_assert_int_eq(s21_parse_str_to_int(str1, &start, &result), 1);
  ck_assert_int_eq(start, 15);
  ck_assert_int_eq(result, 123456789);
  start = 5;
  ck_assert_int_eq(s21_parse_str_to_int(str1, &start, &result), 1);
  ck_assert_int_eq(result, 0);
}
END_TEST

/*s21_parsing_format*/
START_TEST(test_part21_parsing_format_int) {
  struct s21_format_node test;
  s21_size_t start = 0;
  ck_assert_int_eq(s21_parsing_format("- 888.123ld", &start, &test), 1);
  ck_assert_int_eq(test.flag_minus, 1);
  ck_assert_int_eq(test.flag_plus, 0);
  ck_assert_int_eq(test.flag_space, 1);
  ck_assert_int_eq(test.flag_width, 1);
  ck_assert_int_eq(test.width, 888);
  ck_assert_int_eq(test.flag_accuracy, 1);
  ck_assert_int_eq(test.accuracy, 123);
  ck_assert_int_eq(test.len_h, 0);
  ck_assert_int_eq(test.len_l, 1);
  ck_assert_int_eq(test.spec, 2);
}
END_TEST

START_TEST(test_part21_parsing_format_unsint) {
  struct s21_format_node test;
  s21_size_t start = 0;
  ck_assert_int_eq(s21_parsing_format("-.999hu", &start, &test), 1);
  ck_assert_int_eq(test.flag_minus, 1);
  ck_assert_int_eq(test.flag_plus, 0);
  ck_assert_int_eq(test.flag_space, 0);
  ck_assert_int_eq(test.flag_width, 0);
  ck_assert_int_eq(test.width, 0);
  ck_assert_int_eq(test.flag_accuracy, 1);
  ck_assert_int_eq(test.accuracy, 999);
  ck_assert_int_eq(test.len_h, 1);
  ck_assert_int_eq(test.len_l, 0);
  ck_assert_int_eq(test.spec, 5);
}
END_TEST

START_TEST(test_part21_parsing_format_char) {
  struct s21_format_node test;
  s21_size_t start = 0;
  ck_assert_int_eq(s21_parsing_format("-111c", &start, &test), 1);
  ck_assert_int_eq(test.flag_minus, 1);
  ck_assert_int_eq(test.flag_plus, 0);
  ck_assert_int_eq(test.flag_space, 0);
  ck_assert_int_eq(test.flag_width, 1);
  ck_assert_int_eq(test.width, 111);
  ck_assert_int_eq(test.flag_accuracy, 0);
  ck_assert_int_eq(test.accuracy, 0);
  ck_assert_int_eq(test.len_h, 0);
  ck_assert_int_eq(test.len_l, 0);
  ck_assert_int_eq(test.spec, 1);
}
END_TEST

START_TEST(test_part21_parsing_format_float) {
  struct s21_format_node test;
  s21_size_t start = 0;
  ck_assert_int_eq(s21_parsing_format("-+.111f", &start, &test), 1);
  ck_assert_int_eq(test.flag_minus, 1);
  ck_assert_int_eq(test.flag_plus, 1);
  ck_assert_int_eq(test.flag_space, 0);
  ck_assert_int_eq(test.flag_width, 0);
  ck_assert_int_eq(test.width, 0);
  ck_assert_int_eq(test.flag_accuracy, 1);
  ck_assert_int_eq(test.accuracy, 111);
  ck_assert_int_eq(test.len_h, 0);
  ck_assert_int_eq(test.len_l, 0);
  ck_assert_int_eq(test.spec, 3);
}
END_TEST

START_TEST(test_part21_parsing_format_string) {
  struct s21_format_node test;
  s21_size_t start = 0;
  ck_assert_int_eq(s21_parsing_format("248s", &start, &test), 1);
  ck_assert_int_eq(test.flag_minus, 0);
  ck_assert_int_eq(test.flag_plus, 0);
  ck_assert_int_eq(test.flag_space, 0);
  ck_assert_int_eq(test.flag_width, 1);
  ck_assert_int_eq(test.width, 248);
  ck_assert_int_eq(test.flag_accuracy, 0);
  ck_assert_int_eq(test.accuracy, 0);
  ck_assert_int_eq(test.len_h, 0);
  ck_assert_int_eq(test.len_l, 0);
  ck_assert_int_eq(test.spec, 4);
}
END_TEST

/*s21_formatted_char*/
char *test_formatted_ch(struct s21_format_node format, ...) {
  va_list factor;
  va_start(factor, format);
  char *res = s21_formatted_char(format, factor);
  va_end(factor);
  return res;
}

START_TEST(test_part21_formatted_char_1) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5c", &start, &test);
  char *res = test_formatted_ch(test, 'A');
  char str[100];
  sprintf(str, "%5c", 'A');
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_char_2) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("-5c", &start, &test);
  char *res = test_formatted_ch(test, 'A');
  char str[100];
  sprintf(str, "%-5c", 'A');
  ck_assert_str_eq(res, str);
}
END_TEST

/*s21_formatted_int*/
char *test_formatted_i(struct s21_format_node format, ...) {
  va_list factor;
  va_start(factor, format);
  char *res = s21_formatted_int(format, factor);
  va_end(factor);
  return res;
}

START_TEST(test_part21_formatted_int_1) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5d", &start, &test);
  char *res = test_formatted_i(test, 123);
  char str[100];
  sprintf(str, "%5d", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_2) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.5d", &start, &test);
  char *res = test_formatted_i(test, 123);
  char str[100];
  sprintf(str, "%5.5d", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_3) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.5d", &start, &test);
  char *res = test_formatted_i(test, -123);
  char str[100];
  sprintf(str, "%5.5d", -123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_4) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.0d", &start, &test);
  char *res = test_formatted_i(test, 0);
  char str[100];
  sprintf(str, "%5.0d", 0);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_5) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format(" 5.10d", &start, &test);
  char *res = test_formatted_i(test, 123);
  char str[100];
  sprintf(str, "% 5.10d", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_6) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("+5.10d", &start, &test);
  char *res = test_formatted_i(test, 123);
  char str[100];
  sprintf(str, "%+5.10d", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_7) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("- 50.10ld", &start, &test);
  char *res = test_formatted_i(test, 0);
  char str[100];
  sprintf(str, "%- 50.10d", 0);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_int_8) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("+50.10d", &start, &test);
  char *res = test_formatted_i(test, 0);
  char str[100];
  sprintf(str, "%+50.10d", 0);
  ck_assert_str_eq(res, str);
}
END_TEST

/*s21_formatted_float*/
char *test_formatted_fl(struct s21_format_node format, ...) {
  va_list factor;
  va_start(factor, format);
  char *res = s21_formatted_float(format, factor);
  va_end(factor);
  return res;
}

START_TEST(test_part21_formatted_float_1) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.0f", &start, &test);
  char *res = test_formatted_fl(test, 0.0);
  char str[100];
  sprintf(str, "%5.0f", 0.0);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_float_2) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.5f", &start, &test);
  char *res = test_formatted_fl(test, -123.123);
  char str[100];
  sprintf(str, "%5.5f", -123.123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_float_3) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("-50.2f", &start, &test);
  char *res = test_formatted_fl(test, -123.1234567);
  char str[100];
  sprintf(str, "%-50.2f", -123.1234567);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_float_4) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("-50f", &start, &test);
  char *res = test_formatted_fl(test, -123.1234567);
  char str[100];
  sprintf(str, "%-50f", -123.1234567);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_float_5) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("+50.10f", &start, &test);
  char *res = test_formatted_fl(test, 123.1234567);
  char str[100];
  sprintf(str, "%+50.10f", 123.1234567);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_float_6) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("- 50.10f", &start, &test);
  char *res = test_formatted_fl(test, 123.1234567);
  char str[100];
  sprintf(str, "%- 50.10f", 123.1234567);
  ck_assert_str_eq(res, str);
}
END_TEST

/*s21_formatted_str*/
START_TEST(test_part21_formatted_str_1) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("-50.10s", &start, &test);
  char *res = s21_formatted_str(test, "testqwerty1234567890", 21);
  char str[100];
  sprintf(str, "%-50.10s", "testqwerty1234567890");
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_str_2) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("1.10s", &start, &test);
  char *res = s21_formatted_str(test, "testqwerty1234567890", 21);
  char str[100];
  sprintf(str, "%1.10s", "testqwerty1234567890");
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_str_3) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("50s", &start, &test);
  char *res = s21_formatted_str(test, "testqwerty1234567890", 21);
  char str[100];
  sprintf(str, "%50s", "testqwerty1234567890");
  ck_assert_str_eq(res, str);
}
END_TEST

/*s21_formatted_unsing_int*/
char *test_formatted_ui(struct s21_format_node format, ...) {
  va_list factor;
  va_start(factor, format);
  char *res = s21_formatted_unsing_int(format, factor);
  va_end(factor);
  return res;
}

START_TEST(test_part21_formatted_uint_1) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5u", &start, &test);
  char *res = test_formatted_ui(test, 123);
  char str[100];
  sprintf(str, "%5u", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_uint_2) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.5u", &start, &test);
  char *res = test_formatted_ui(test, 123);
  char str[100];
  sprintf(str, "%5.5u", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_uint_3) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.0u", &start, &test);
  char *res = test_formatted_ui(test, 0);
  char str[100];
  sprintf(str, "%5.0u", 0);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_uint_4) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.10u", &start, &test);
  char *res = test_formatted_ui(test, 123);
  char str[100];
  sprintf(str, "%5.10u", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_uint_5) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("5.10u", &start, &test);
  char *res = test_formatted_ui(test, 123);
  char str[100];
  sprintf(str, "%5.10u", 123);
  ck_assert_str_eq(res, str);
}
END_TEST

START_TEST(test_part21_formatted_uint_6) {
  struct s21_format_node test;
  s21_size_t start = 0;
  s21_parsing_format("50.10lu", &start, &test);
  char *res = test_formatted_ui(test, 0);
  char str[100];
  sprintf(str, "%50.10lu", (long)0);
  ck_assert_str_eq(res, str);
}
END_TEST

Suite *part2_supp1_test_suite(void) {
  Suite *suite = suite_create("Strings Part2.1 Support funcions");
  TCase *tcase_prep_format, *tcase_find_format_errors, *tcase_parse_str_to_int,
      *tcase_parsing_format, *tcase_formatted_char, *tcase_formatted_int,
      *tcase_formatted_float, *tcase_formatted_str, *tcase_formatted_uint;

  tcase_prep_format = tcase_create("tcase_prep_format");
  tcase_add_test(tcase_prep_format, test_part21_prep_format);
  suite_add_tcase(suite, tcase_prep_format);

  tcase_find_format_errors = tcase_create("tcase_find_format_errors");
  tcase_add_test(tcase_find_format_errors, test_part21_find_format_errors);
  suite_add_tcase(suite, tcase_find_format_errors);

  tcase_parse_str_to_int = tcase_create("tcase_parse_str_to_int");
  tcase_add_test(tcase_parse_str_to_int, test_part21_parse_str_to_int);
  suite_add_tcase(suite, tcase_parse_str_to_int);

  tcase_parsing_format = tcase_create("tcase_parsing_format");
  tcase_add_test(tcase_parsing_format, test_part21_parsing_format_int);
  tcase_add_test(tcase_parsing_format, test_part21_parsing_format_unsint);
  tcase_add_test(tcase_parsing_format, test_part21_parsing_format_char);
  tcase_add_test(tcase_parsing_format, test_part21_parsing_format_float);
  tcase_add_test(tcase_parsing_format, test_part21_parsing_format_string);
  suite_add_tcase(suite, tcase_parsing_format);

  tcase_formatted_char = tcase_create("tcase_formatted_char");
  tcase_add_test(tcase_formatted_char, test_part21_formatted_char_1);
  tcase_add_test(tcase_formatted_char, test_part21_formatted_char_2);
  suite_add_tcase(suite, tcase_formatted_char);

  tcase_formatted_int = tcase_create("tcase_formatted_int");
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_1);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_2);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_3);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_4);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_5);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_6);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_7);
  tcase_add_test(tcase_formatted_int, test_part21_formatted_int_8);
  suite_add_tcase(suite, tcase_formatted_int);

  tcase_formatted_float = tcase_create("tcase_formatted_float");
  tcase_add_test(tcase_formatted_float, test_part21_formatted_float_1);
  tcase_add_test(tcase_formatted_float, test_part21_formatted_float_2);
  tcase_add_test(tcase_formatted_float, test_part21_formatted_float_3);
  tcase_add_test(tcase_formatted_float, test_part21_formatted_float_4);
  tcase_add_test(tcase_formatted_float, test_part21_formatted_float_5);
  tcase_add_test(tcase_formatted_float, test_part21_formatted_float_6);
  suite_add_tcase(suite, tcase_formatted_float);

  tcase_formatted_str = tcase_create("tcase_formatted_str");
  tcase_add_test(tcase_formatted_str, test_part21_formatted_str_1);
  tcase_add_test(tcase_formatted_str, test_part21_formatted_str_2);
  tcase_add_test(tcase_formatted_str, test_part21_formatted_str_3);
  suite_add_tcase(suite, tcase_formatted_str);

  tcase_formatted_uint = tcase_create("tcase_formatted_uint");
  tcase_add_test(tcase_formatted_uint, test_part21_formatted_uint_1);
  tcase_add_test(tcase_formatted_uint, test_part21_formatted_uint_2);
  tcase_add_test(tcase_formatted_uint, test_part21_formatted_uint_3);
  tcase_add_test(tcase_formatted_uint, test_part21_formatted_uint_4);
  tcase_add_test(tcase_formatted_uint, test_part21_formatted_uint_5);
  tcase_add_test(tcase_formatted_uint, test_part21_formatted_uint_6);
  suite_add_tcase(suite, tcase_formatted_uint);

  return suite;
}