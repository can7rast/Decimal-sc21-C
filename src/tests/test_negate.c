#include "tests.h"

START_TEST(test_1) {
  s21_decimal first = {{196008, 0, 0, 2147680256}};
  s21_negate(first, &first);
  ck_assert_int_eq(get_sign(first), 0);
}
END_TEST

START_TEST(test_2) {
  s21_decimal first = {{196008, 0, 0, 196608}};
  s21_negate(first, &first);
  ck_assert_int_eq(get_sign(first), 1);
}
END_TEST

Suite *s21_suite_negate(void) {
  Suite *suite = suite_create("s21_suite_negate");
  TCase *test_case = tcase_create("Test case");
  tcase_add_test(test_case, test_1);
  tcase_add_test(test_case, test_2);
  suite_add_tcase(suite, test_case);
  return suite;
}