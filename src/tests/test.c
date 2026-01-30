#include "tests.h"

#define RESET "\033[0m"
#define GREEN "\033[32m"
#define RED "\033[31m"

int main() {
  SRunner *sr = srunner_create(s21_suite_add());
  srunner_add_suite(sr, s21_suite_sub());
  srunner_add_suite(sr, s21_suite_div());
  srunner_add_suite(sr, s21_suite_mul());

  srunner_add_suite(sr, s21_suite_is_less());
  srunner_add_suite(sr, s21_suite_is_less_or_equal());
  srunner_add_suite(sr, s21_suite_is_greater());
  srunner_add_suite(sr, s21_suite_is_greater_or_equal());
  srunner_add_suite(sr, s21_suite_is_equal());
  srunner_add_suite(sr, s21_suite_is_not_equal());

  srunner_add_suite(sr, s21_suite_from_int_to_decimal());
  srunner_add_suite(sr, s21_suite_from_decimal_to_int());
  srunner_add_suite(sr, s21_suite_from_float_to_decimal());
  srunner_add_suite(sr, s21_suite_from_decimal_to_float());

  srunner_add_suite(sr, s21_suite_floor());
  srunner_add_suite(sr, s21_suite_round());
  srunner_add_suite(sr, s21_suite_truncate());
  srunner_add_suite(sr, s21_suite_negate());
  srunner_run_all(sr, CK_NORMAL);
  int number_failed = srunner_ntests_failed(sr);
  int number_passed = srunner_ntests_run(sr) - number_failed;

  if (number_failed) {
    printf(RED "FAILED: %d\n" RESET, number_failed);
  } else {
    printf(GREEN "SUCCESS: %d\n" RESET, number_passed);
  }
  srunner_free(sr);
  return 0;
}