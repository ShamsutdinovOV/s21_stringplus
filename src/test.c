#include <check.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "./test-cases/tests-part1.c"
#include "./test-cases/tests-part2-supp1.c"
#include "./test-cases/tests-part2-supp2.c"
#include "./test-cases/tests-part2.c"
#include "./test-cases/tests-part5.c"

Suite *part1_test_suite(void);
Suite *part2_test_suite(void);
Suite *part2_supp1_test_suite(void);
Suite *part2_supp2_test_suite(void);
Suite *part5_test_suite(void);

int main() {
  Suite *suite_part1 = part1_test_suite();
  Suite *suite_part2 = part2_test_suite();
  Suite *suite_part2_supp1 = part2_supp1_test_suite();
  Suite *suite_part2_supp2 = part2_supp2_test_suite();
  Suite *suite_part5 = part5_test_suite();
  SRunner *suite_runner = srunner_create(suite_part1);
  srunner_add_suite(suite_runner, suite_part2);
  srunner_add_suite(suite_runner, suite_part2_supp1);
  srunner_add_suite(suite_runner, suite_part2_supp2);
  srunner_add_suite(suite_runner, suite_part5);

  srunner_run_all(suite_runner, CK_NORMAL);
  int failed_count = srunner_ntests_failed(suite_runner);
  srunner_free(suite_runner);

  return (failed_count != 0) ? EXIT_FAILURE : EXIT_SUCCESS;
}
