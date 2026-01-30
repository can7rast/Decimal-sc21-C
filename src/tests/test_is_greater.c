#include "tests.h"

START_TEST(test_1) {
  s21_decimal first = {{123, 0, 0, 0}};
  s21_decimal second = {{123, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_2) {
  s21_decimal first = {{120, 0, 0, 0}};
  s21_decimal second = {{123, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_3) {
  s21_decimal first = {{125, 0, 0, 0}};
  s21_decimal second = {{123, 0, 0, 0}};
  ck_assert_int_eq(s21_is_greater(first, second), 1);
}
END_TEST

START_TEST(test_4) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_sign(&first, 1);
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_5) {
  s21_decimal first = {{257, 256, 0, 0}};
  s21_decimal second = {{257, 257, 0, 0}};
  set_exp(&first, 11);
  set_exp(&second, 10);
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_6) {
  s21_decimal first = {{257, 256, 0, 0}};
  s21_decimal second = {{257, 257, 0, 0}};
  set_exp(&first, 10);
  set_exp(&second, 11);
  ck_assert_int_eq(s21_is_greater(first, second), 1);
}
END_TEST

START_TEST(test_7) {
  s21_decimal first = {{0, 0, 0, 0}};
  s21_decimal second = {{257, 0, 0, 0}};
  set_sign(&first, 1);
  set_sign(&second, 1);
  ck_assert_int_eq(s21_is_greater(first, second), 1);
}
END_TEST

START_TEST(test_8) {
  s21_decimal first = {{0, 0, 12345, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_sign(&first, 1);
  set_sign(&second, 1);
  set_exp(&first, 12);
  set_exp(&second, 11);
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_9) {
  s21_decimal first = {{0, 0, 12345, 0}};
  s21_decimal second = {{0, 0, 12345, 0}};
  set_sign(&first, 1);
  set_sign(&second, 1);
  set_exp(&first, 10);
  set_exp(&second, 11);
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_10) {
  s21_decimal first = {{0, 0, 12345, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_sign(&first, 1);
  set_sign(&second, 1);
  set_exp(&first, 20);
  set_exp(&second, 20);
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

START_TEST(test_11) {
  s21_decimal first = {{0, 0, 1, 0}};
  s21_decimal second = {{0, 0, 0, 0}};
  set_sign(&first, 1);
  ck_assert_int_eq(s21_is_greater(first, second), 0);
}
END_TEST

Suite *s21_suite_is_greater(void) {
  Suite *suite = suite_create("s21_suite_is_greater");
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
  tcase_add_test(test_case, test_10);
  tcase_add_test(test_case, test_11);
  suite_add_tcase(suite, test_case);
  return suite;
}