#include <check.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

#include "../s21_string.h"

/*1*/
START_TEST(test_memchr) {
  const char *line =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789~`!@#$^&*("
      ")_-+/*";
  for (char c = -128; c < 127; c++) {
    for (s21_size_t i = 0; i < 12; i++) {
      ck_assert_ptr_eq(memchr(line, c, i), s21_memchr(line, c, i));
    }
  }
}
END_TEST

/*2*/
START_TEST(test_memcmp) {
  char *memcmp_str[7] = {"hello!",        "",           "NULL",
                         "QWERTYqwerty",  "1234567890", "@qwerty111_!#$^&*()",
                         "ooooooAooooooo"};
  char *memcmp_str1[7] = {"hello!hello!", "",         "Nu",       "QWERT",
                          "12340",        "@qwerty1", "ooooooBoo"};

  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 15; j++) {
      ck_assert_int_eq(memcmp(memcmp_str[i], memcmp_str1[i], j),
                       s21_memcmp(memcmp_str[i], memcmp_str1[i], j));
    }
  }
}
END_TEST

/*3*/
START_TEST(test_memcpy) {
  char memcpy_str[6][100] = {"hello!",     "",
                             "NULL",       "QWERTYqwerty",
                             "1234567890", "@qwerty111_!#$^&*()"};
  char s21memcpy_str[6][100] = {"hello!",     "",
                                "NULL",       "QWERTYqwerty",
                                "1234567890", "@qwerty111_!#$^&*()"};
  char *memcpy_str1[6] = {"1234567890", "QWERTYqwerty", "",
                          "123",        "123",          "@123!#$^&*()"};

  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 20; j++) {
      char *memcpy_test = (char *)memcpy(memcpy_str[i], memcpy_str1[i], j);
      char *s21memcpy_test =
          (char *)s21_memcpy(s21memcpy_str[i], memcpy_str1[i], j);
      ck_assert_str_eq(memcpy_test, s21memcpy_test);
    }
  }
}
END_TEST

/*4*/
START_TEST(test_memset) {
  char *str1 = calloc(127, sizeof(char));
  char *str2 = calloc(127, sizeof(char));
  for (s21_size_t i = 0; i < 127; i++) {
    char c = (char)i;
    memset(str1, c, i);
    s21_memset(str2, c, i);
    ck_assert_str_eq(str1, str2);
  }
  memset(str1, '\0', 15);
  s21_memset(str2, '\0', 15);
  ck_assert_str_eq(str1, str2);
  free(str1);
  free(str2);
}
END_TEST

/*5*/
START_TEST(test_strncat) {
  for (int n = 0; n < 11; n++) {
    char str1[50] = "qwertyuiop";
    char str2[50] = "asdfghjkl;'";
    char str3[50] = "zxcvbnm,.";
    char str4[50] = "";
    s21_strncat(str1, str2, n);
    strncat(str1, str2, n);
    ck_assert_str_eq(s21_strncat(str1, str2, n), strncat(str1, str2, n));
    ck_assert_str_eq(s21_strncat(str2, str3, n), strncat(str2, str3, n));
    ck_assert_str_eq(s21_strncat(str3, str4, n), strncat(str3, str4, n));
    ck_assert_str_eq(s21_strncat(str4, str1, n), strncat(str4, str1, n));
  }
}
END_TEST

/*6*/
START_TEST(test_strchr) {
  char *str1 =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789~`!@#$^&*("
      ")_-+/*";
  char *str2 = "";
  for (char c = 0; c < 127; c++) {
    if (s21_strchr(str1, c) && strchr(str1, c))
      ck_assert_str_eq(s21_strchr(str1, c), strchr(str1, c));
    if (s21_strchr(str2, c) && strchr(str2, c))
      ck_assert_str_eq(s21_strchr(str2, c), strchr(str2, c));
  }
}
END_TEST

/*7*/
START_TEST(test_strncmp) {
  char *line1[7] = {"hello!",        "",           "NULL",
                    "QWERTYqwerty",  "1234567890", "@qwerty111_!#$^&*()",
                    "ooooooAooooooo"};
  char *line2[7] = {"hello!hello!", "",         "Nu",       "QWERT",
                    "12340",        "@qwerty1", "ooooooBoo"};

  for (int i = 0; i < 6; i++) {
    for (int j = 0; j < 15; j++) {
      int res1 = (strncmp(line1[i], line2[i], j) >= 0) ? 1 : 0;
      int res2 = (s21_strncmp(line1[i], line2[i], j) >= 0) ? 1 : 0;
      ck_assert_int_eq(res1, res2);
      // ck_assert_int_eq(strncmp(line1[i], line2[i], j), s21_strncmp(line1[i],
      // line2[i], j));
    }
  }
}
END_TEST

/*8*/
START_TEST(test_strncpy) {
  char str1[6][100] = {"hello!",       "",           "NULL",
                       "QWERTYqwerty", "1234567890", "@qwerty111_!#$^&*()"};
  char str2[6][100] = {"hello!",       "",           "NULL",
                       "QWERTYqwerty", "1234567890", "@qwerty111_!#$^&*()"};
  char *str3[6] = {"1234567890", "QWERTYqwerty", "",
                   "123",        "123",          "@123!#$^&*()"};

  for (int i = 0; i < 6; i++) {
    for (s21_size_t j = 0; j < 20; j++) {
      char *strncpy_test = (char *)strncpy(str1[i], str3[i], j);
      char *s21strncpy_test = (char *)s21_strncpy(str2[i], str3[i], j);
      ck_assert_str_eq(s21strncpy_test, strncpy_test);
    }
  }
}
END_TEST

/*9*/
START_TEST(test_strcspn) {
  char *strcspn_str[6] = {
      "hello!",
      "",
      "qwertyuiop[]asdfghjkl;'zxcvbnm,./QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./",
      "QWERTYqwerty",
      "1234567890",
      "@qwerty111_!#$^&*()"};
  char *strcspn_str1[6] = {"qwerty", "qwerty", ";./,", "qwerty", "0987", "123"};

  for (int i = 0; i < 6; i++) {
    if (strcspn_str[i] && strcspn_str1[i]) {
      size_t strcspn_test = strcspn(strcspn_str[i], strcspn_str1[i]);
      s21_size_t s21strcspn_test = s21_strcspn(strcspn_str[i], strcspn_str1[i]);
      ck_assert_int_eq(strcspn_test, s21strcspn_test);
    }
  }
  const char *str1 =
      "qwertyuiop[]asdfghjkl;'zxcvbnm,./QWERTYUIOP[]ASDFGHJKL;'ZXCVBNM,./";

  for (char c = 0; c < 127; c++) {
    char *C = (char *)&c;
    ck_assert_int_eq(s21_strcspn(str1, C), strcspn(str1, C));
  }
}
END_TEST

/*10*/
START_TEST(test_strerror) {
  for (int i = 12; i < 41; i++) {
    char *str = s21_strerror(i);

    ck_assert_str_eq(str, strerror(i));
    if (i < 0 || i >= 107) {
      free(str);
    }
  }
}
END_TEST

/*11*/
START_TEST(test_strlen) {
  char str[50] = {'\0'};
  ck_assert_int_eq(s21_strlen(str), strlen(str));
  for (int i = 0; i < 49; i++) {
    for (int j = 0; j < 128; j++) {
      str[i] = j;
      ck_assert_int_eq(s21_strlen(str), strlen(str));
    }
  }
}
END_TEST

/*12*/
START_TEST(test_strpbrk) {
  char *str1 = "sdjvbweuiog";
  char *str2 = "q['a;.x;werskn]";
  char *str3 = "sodifhq'waFCHUFYF";
  char *str4 = "aaaaaaaaaaaaaaaaaaxa";
  char *str5 = "qweartyuiop[asdfghjklbb";

  ck_assert_str_eq(strpbrk(str1, str2), s21_strpbrk(str1, str2));
  ck_assert_str_eq(strpbrk(str2, str3), s21_strpbrk(str2, str3));
  ck_assert_str_eq(strpbrk(str3, str4), s21_strpbrk(str3, str4));
  ck_assert_str_eq(strpbrk(str4, str5), s21_strpbrk(str4, str5));
  ck_assert_str_eq(strpbrk(str5, str1), s21_strpbrk(str5, str1));
}
END_TEST

/*13*/
START_TEST(test_strrchr) {
  const char *str1 =
      "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789~`!@#$^&*("
      ")_-+/*";
  const char *str2 = "";
  for (char c = 0; c < 127; c++) {
    ck_assert_ptr_eq(s21_strrchr(str1, c), strrchr(str1, c));
    ck_assert_ptr_eq(s21_strrchr(str2, c), strrchr(str2, c));
  }
}
END_TEST

/*14*/
START_TEST(test_strstr) {
  char *strstr_str[6] = {"hello!",       "",           "NULL",
                         "QWERTYqwerty", "1234567890", "@qwerty111_!#$^&*()"};
  char *strstr_str1[6] = {"lo!", "qwerty", "qwerty", "qwerty", "678", "123"};

  for (int i = 0; i < 6; i++) {
    if (strstr_str[i] && strstr_str1[i]) {
      char *strstr_test = strstr(strstr_str[i], strstr_str1[i]);
      char *s21strstr_test = s21_strstr(strstr_str[i], strstr_str1[i]);
      if (strstr_test && s21strstr_test)
        ck_assert_str_eq(s21strstr_test, strstr_test);
    }
  }
}
END_TEST

/*15*/
START_TEST(test_strtok) {
  char strtok_str[] = "qwerty asdfgh,. zxcvbn QWERTY .,,,,,-ASDF";
  char s21strtok_str[] = "qwerty asdfgh,. zxcvbn QWERTY .,,,,,-ASDF";
  char *token1 = strtok(strtok_str, " ,.-");
  char *token2 = s21_strtok(s21strtok_str, " ,.-");
  while (token1 != NULL && token2 != NULL) {
    ck_assert_str_eq(token1, token2);
    token1 = strtok(NULL, " ,.-");
    token2 = s21_strtok(NULL, " ,.-");
  }
  ck_assert_ptr_eq(token1, token2);
}
END_TEST

Suite *part1_test_suite(void) {
  Suite *suite = suite_create("Strings Part1");
  TCase *tcase_memchr, *tcase_memcmp, *tcase_memcpy, *tcase_memset,
      *tcase_strncat, *tcase_strchr, *tcase_strncmp, *tcase_strncpy,
      *tcase_strcspn, *tcase_strerror, *tcase_strlen, *tcase_strpbrk,
      *tcase_strrchr, *tcase_strstr, *tcase_strtok;

  tcase_memchr = tcase_create("tcase_memchr");
  tcase_add_test(tcase_memchr, test_memchr);
  suite_add_tcase(suite, tcase_memchr);

  tcase_memcmp = tcase_create("tcase_memcmp");
  tcase_add_test(tcase_memcmp, test_memcmp);
  suite_add_tcase(suite, tcase_memcmp);

  tcase_memcpy = tcase_create("tcase_memcpy");
  tcase_add_test(tcase_memcpy, test_memcpy);
  suite_add_tcase(suite, tcase_memcpy);

  tcase_memset = tcase_create("tcase_memset");
  tcase_add_test(tcase_memset, test_memset);
  suite_add_tcase(suite, tcase_memset);

  tcase_strncat = tcase_create("tcase_strncat");
  tcase_add_test(tcase_strncat, test_strncat);
  suite_add_tcase(suite, tcase_strncat);

  tcase_strchr = tcase_create("tcase_strchr");
  tcase_add_test(tcase_strchr, test_strchr);
  suite_add_tcase(suite, tcase_strchr);

  tcase_strncmp = tcase_create("tcase_strncmp");
  tcase_add_test(tcase_strncmp, test_strncmp);
  suite_add_tcase(suite, tcase_strncmp);

  tcase_strncpy = tcase_create("tcase_strncpy");
  tcase_add_test(tcase_strncpy, test_strncpy);
  suite_add_tcase(suite, tcase_strncpy);

  tcase_strcspn = tcase_create("tcase_strcspn");
  tcase_add_test(tcase_strcspn, test_strcspn);
  suite_add_tcase(suite, tcase_strcspn);

  tcase_strerror = tcase_create("tcase_strerror");
  tcase_add_test(tcase_strerror, test_strerror);
  suite_add_tcase(suite, tcase_strerror);

  tcase_strlen = tcase_create("tcase_strlen");
  tcase_add_test(tcase_strlen, test_strlen);
  suite_add_tcase(suite, tcase_strlen);

  tcase_strpbrk = tcase_create("tcase_strpbrk");
  tcase_add_test(tcase_strpbrk, test_strpbrk);
  suite_add_tcase(suite, tcase_strpbrk);

  tcase_strrchr = tcase_create("tcase_strrchr");
  tcase_add_test(tcase_strrchr, test_strrchr);
  suite_add_tcase(suite, tcase_strrchr);

  tcase_strstr = tcase_create("tcase_strstr");
  tcase_add_test(tcase_strstr, test_strstr);
  suite_add_tcase(suite, tcase_strstr);

  tcase_strtok = tcase_create("tcase_strtok");
  tcase_add_test(tcase_strtok, test_strtok);
  suite_add_tcase(suite, tcase_strtok);

  return suite;
}
