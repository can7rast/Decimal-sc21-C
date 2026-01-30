#include "tests.h"

START_TEST(test_1) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_sign(&first, 1);
  ck_assert_int_eq(s21_is_not_equal(first, second), 0);
}
END_TEST

START_TEST(test_2) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{12, 0, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(first, second), 1);
}
END_TEST

START_TEST(test_3) {
  s21_decimal first = {{765, 0, 0, 0}};
  s21_decimal second = {{765, 0, 0, 0}};
  set_sign(&second, 1);
  ck_assert_int_eq(s21_is_not_equal(first, second), 1);
}
END_TEST

START_TEST(test_4) {
  s21_decimal first = {{123, 456, 0, 0}};
  s21_decimal second = {{123, 456, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(first, second), 0);
}
END_TEST

START_TEST(test_5) {
  s21_decimal first = {{123, 456, 0, 0}};
  s21_decimal second = {{123, 567, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(first, second), 1);
}
END_TEST

START_TEST(test_6) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_exp(&first, 3);
  set_exp(&second, 3);
  ck_assert_int_eq(s21_is_not_equal(first, second), 0);
}
END_TEST

START_TEST(test_7) {
  s21_decimal first = {{288, 0, 0, 0}};
  s21_decimal second = {{300, 0, 0, 0}};
  set_exp(&first, 3);
  set_exp(&second, 3);
  ck_assert_int_eq(s21_is_not_equal(first, second), 1);
}
END_TEST

START_TEST(test_8) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_exp(&first, 4);
  set_exp(&second, 5);
  ck_assert_int_eq(s21_is_not_equal(first, second), 0);
}
END_TEST

START_TEST(test_9) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_not_equal(first, second), 0);
}
END_TEST

Suite *s21_suite_is_not_equal(void) {
  Suite *suite = suite_create("s21_suite_is_not_equal");
  TCase *test_case = tcase_create("Test case");
  tcase_add_test(test_case, test_1);
  tcase_add_test(test_case, test_2);
  tcase_add_test(test_case, test_3);
  tcase_add_test(test_case, test_4);
  tcase_add_test(test_case, test_5);
  tcase_add_test(test_case, test_6);
  tcase_add_test(test_case, test_7);
  tcase_add_test(test_case, test_8);
  tcase_add_test(test_case, test_9);
  suite_add_tcase(suite, test_case);
  return suite;
}