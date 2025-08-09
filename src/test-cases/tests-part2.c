#include <check.h>
#include <string.h>

#include "../s21_sprintf.h"

START_TEST(test_part2_sprintf_d) {
  char str[100];
  char str2[100];
  sprintf(str, "%d", 0);
  s21_sprintf(str2, "%d", 0);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%d", 4);
  s21_sprintf(str2, "%d", 4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%d", -4);
  s21_sprintf(str2, "%d", -4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-10.3d", 4);
  s21_sprintf(str2, "%-10.3d", 4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-10.3d", -4);
  s21_sprintf(str2, "%-10.3d", -4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-3.10d", 4);
  s21_sprintf(str2, "%-3.10d", 4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+2.2d", 1000001);
  s21_sprintf(str2, "%+2.2d", 1000001);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+.2d", 1000003);
  s21_sprintf(str2, "%+.2d", 1000003);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+2.d", 1000004);
  s21_sprintf(str2, "%+2.d", 1000004);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+.2d", -1000005);
  s21_sprintf(str2, "%+.2d", -1000005);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%16.15d", -1000007);
  s21_sprintf(str2, "%16.15d", -1000007);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%15.15d", -1000008);
  s21_sprintf(str2, "%15.15d", -1000008);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%2.12d", 1000011);
  s21_sprintf(str2, "%2.12d", 1000011);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+2.2d", -1000016);
  s21_sprintf(str2, "%+2.2d", -1000016);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%d%%\n", 1000017);
  s21_sprintf(str2, "%d%%\n", 1000017);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-12.2d", -1000023);
  s21_sprintf(str2, "%-12.2d", -1000023);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+-2.2d", 1000027);
  s21_sprintf(str2, "%+-2.2d", 1000027);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+-2.2d", 1000028);
  s21_sprintf(str2, "%+-2.2d", 1000028);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-d%%\n", 1000029);
  s21_sprintf(str2, "%-d%%\n", 1000029);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-.2d", 1000030);
  s21_sprintf(str2, "%-.2d", 1000030);
  sprintf(str, "%+-10d", 1000034);
  s21_sprintf(str2, "%+-10d", 1000034);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%.15d", 1000038);
  s21_sprintf(str2, "%.15d", 1000038);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+.15d", 1000039);
  s21_sprintf(str2, "%+.15d", 1000039);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+.8d", 1000046);
  s21_sprintf(str2, "%+.8d", 1000046);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+-.8d", 1000047);
  s21_sprintf(str2, "%+-.8d", 1000047);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%+-10.8d", -1000050);
  s21_sprintf(str2, "%+-10.8d", -1000050);
  ck_assert_str_eq(str, str2);
}
END_TEST

START_TEST(test_part2_sprintf_c) {
  char test_str[6] = {'A', ' ', '1', '&', 'C', 'q'};
  for (int i = 0; i < 6; i++) {
    char buffer[1000];
    char buffer_orig[1000];
    s21_size_t res1 =
        s21_sprintf(buffer, "Количество баллов команды %c: 30", test_str[i]);
    s21_size_t res2 =
        sprintf(buffer_orig, "Количество баллов команды %c: 30", test_str[i]);
    ck_assert_str_eq(buffer, buffer_orig);
    ck_assert_int_eq(res1, res2);
    res1 =
        s21_sprintf(buffer, "Количество баллов команды %60c: 30", test_str[i]);
    res2 =
        sprintf(buffer_orig, "Количество баллов команды %60c: 30", test_str[i]);
    ck_assert_str_eq(buffer, buffer_orig);
    ck_assert_int_eq(res1, res2);
    res1 =
        s21_sprintf(buffer, "Количество баллов команды %-5c: 30", test_str[i]);
    res2 =
        sprintf(buffer_orig, "Количество баллов команды %-5c: 30", test_str[i]);
    ck_assert_str_eq(buffer, buffer_orig);
    ck_assert_int_eq(res1, res2);
  }
}
END_TEST

START_TEST(test_part2_sprintf_f) {
  char buffer[1000];
  char buffer2[1000];
  double number;

  number = 123.456;
  int result = s21_sprintf(buffer, "%+f", number);
  int result2 = sprintf(buffer2, "%+f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = -123.456;
  result = s21_sprintf(buffer, "%+f", number);
  result2 = sprintf(buffer2, "%+f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = 0.0;
  result = s21_sprintf(buffer, "%+f", number);
  result2 = sprintf(buffer2, "%+f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = 123.456789;
  result = s21_sprintf(buffer, "%+.2f", number);
  result2 = sprintf(buffer2, "%+.2f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = -123.456789;
  result = s21_sprintf(buffer, "%+.2f", number);
  result2 = sprintf(buffer2, "%+.2f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = 0.0;
  result = s21_sprintf(buffer, "%+.2f", number);
  result2 = sprintf(buffer2, "%+.2f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  result = s21_sprintf(buffer, "% f", number);
  result2 = sprintf(buffer2, "% f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = 13.092002;
  result = s21_sprintf(buffer, "%10.2f", number);
  result2 = sprintf(buffer2, "%10.2f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  result = s21_sprintf(buffer, "%-10.2f", number);
  result2 = sprintf(buffer2, "%-10.2f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);

  number = 0.000001;
  result = s21_sprintf(buffer, "%+f", number);
  result2 = sprintf(buffer2, "%+f", number);
  ck_assert_str_eq(buffer, buffer2);
  ck_assert_int_eq(result, result2);
}
END_TEST

START_TEST(test_part2_sprintf_s) {
  char *test_str[6] = {"Rubin",          " ",           "0", "$@!   ",
                       "Спартак12345!;", "|111/| §...."};
  for (int i = 0; i < 6; i++) {
    char buffer[1000];
    char buffer_orig[1000];
    s21_size_t res1 =
        s21_sprintf(buffer, "Количество баллов команды %s: 30", test_str[i]);
    s21_size_t res2 =
        sprintf(buffer_orig, "Количество баллов команды %s: 30", test_str[i]);
    ck_assert_str_eq(buffer, buffer_orig);
    ck_assert_int_eq(res1, res2);
    res1 =
        s21_sprintf(buffer, "Количество баллов команды %60s: 30", test_str[i]);
    res2 =
        sprintf(buffer_orig, "Количество баллов команды %60s: 30", test_str[i]);
    ck_assert_str_eq(buffer, buffer_orig);
    ck_assert_int_eq(res1, res2);
    res1 =
        s21_sprintf(buffer, "Количество баллов команды %-1s: 30", test_str[i]);
    res2 =
        sprintf(buffer_orig, "Количество баллов команды %-1s: 30", test_str[i]);
    ck_assert_str_eq(buffer, buffer_orig);
    ck_assert_int_eq(res1, res2);
  }
}
END_TEST

START_TEST(test_part2_sprintf_u) {
  char str[100];
  char str2[100];
  sprintf(str, "%2.5u", (unsigned int)4);
  s21_sprintf(str2, "%2.5u", 4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%-u", (unsigned int)6);
  s21_sprintf(str2, "%-u", 6);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%hu", (unsigned short)4);
  s21_sprintf(str2, "%hu", (unsigned short)4);
  ck_assert_str_eq(str, str2);
  sprintf(str, "%2u", (unsigned int)4);
  s21_sprintf(str2, "%2u", 4);
  ck_assert_str_eq(str, str2);
}
END_TEST

Suite *part2_test_suite(void) {
  Suite *suite = suite_create("Strings Part2");
  TCase *tcase_sprintf_c, *tcase_sprintf_d, *tcase_sprintf_f, *tcase_sprintf_s,
      *tcase_sprintf_u;

  tcase_sprintf_c = tcase_create("tcase_sprintf_c");
  tcase_add_test(tcase_sprintf_c, test_part2_sprintf_c);
  suite_add_tcase(suite, tcase_sprintf_c);

  tcase_sprintf_d = tcase_create("tcase_sprintf_d");
  tcase_add_test(tcase_sprintf_d, test_part2_sprintf_d);
  suite_add_tcase(suite, tcase_sprintf_d);

  tcase_sprintf_f = tcase_create("tcase_sprintf_f");
  tcase_add_test(tcase_sprintf_f, test_part2_sprintf_f);
  suite_add_tcase(suite, tcase_sprintf_f);

  tcase_sprintf_s = tcase_create("tcase_sprintf_s");
  tcase_add_test(tcase_sprintf_s, test_part2_sprintf_s);
  suite_add_tcase(suite, tcase_sprintf_s);

  tcase_sprintf_u = tcase_create("tcase_sprintf_u");
  tcase_add_test(tcase_sprintf_u, test_part2_sprintf_u);
  suite_add_tcase(suite, tcase_sprintf_u);

  return suite;
}