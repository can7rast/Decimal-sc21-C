#include "tests.h"
START_TEST(test1) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = 1.25;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{125, 0, 0, 0}};
  set_exp(&res, 2);
  float r1, r2;
  s21_from_decimal_to_float(temp, &r1);
  s21_from_decimal_to_float(res, &r2);
  int ok = fabsf(r2 - r1) <= 1e-7;
  ck_assert_int_eq(1, ok);
}
END_TEST

START_TEST(test2) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = -1.25;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{125, 0, 0, 0}};
  set_exp(&res, 2);
  set_sign(&res, 1);
  ck_assert_int_eq(s21_is_equal(temp, res), 1);
}
END_TEST

START_TEST(test3) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = 42.0;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{42, 0, 0, 0}};
  set_exp(&res, 0);
  ck_assert_int_eq(s21_is_equal(temp, res), 1);
}
END_TEST

START_TEST(test4) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = 0.0;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{0, 0, 0, 0}};
  set_exp(&res, 0);
  ck_assert_int_eq(s21_is_equal(temp, res), 1);
}
END_TEST

START_TEST(test5) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = 12345.678;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{12345678, 0, 0, 0}};
  set_exp(&res, 3);
  ck_assert_int_eq(s21_is_equal(temp, res), 1);
}
END_TEST

START_TEST(test6) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = 0.000123;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{123, 0, 0, 0}};
  set_exp(&res, 6);
  float r1, r2;
  s21_from_decimal_to_float(temp, &r1);
  s21_from_decimal_to_float(res, &r2);
  int ok = fabsf(r2 - r1) <= 1e-7;
  ck_assert_int_eq(1, ok);
}
END_TEST

START_TEST(test7) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = -9876.54321;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{9876543, 0, 0, 0}};
  set_exp(&res, 3);
  set_sign(&res, 1);
  ck_assert_int_eq(s21_is_equal(temp, res), 1);
}
END_TEST

START_TEST(test8) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = FLT_MAX;
  int result = s21_from_float_to_decimal(value, &temp);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test9) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = FLT_MIN;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{1175494, 0, 0, 0}};
  set_exp(&res, 44);
  float r1, r2;
  s21_from_decimal_to_float(temp, &r1);
  s21_from_decimal_to_float(res, &r2);
  int ok = fabsf(r2 - r1) <= 1e-7;
  ck_assert_int_eq(1, ok);
}
END_TEST

START_TEST(test10) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = 1234567.89;
  s21_from_float_to_decimal(value, &temp);
  s21_decimal res = {{12345679, 0, 0, 0}};
  set_exp(&res, 1);
  ck_assert_int_eq(s21_is_equal(temp, res), 1);
}
END_TEST

START_TEST(test11) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = INFINITY;
  int result = s21_from_float_to_decimal(value, &temp);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test12) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = NAN;
  int result = s21_from_float_to_decimal(value, &temp);
  ck_assert_int_eq(result, 1);
  s21_decimal zero = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(temp, zero), 1);
}
END_TEST

START_TEST(test13) {
  s21_decimal temp = {{0, 0, 0, 0}};
  float value = -3.4028235e38;
  int result = s21_from_float_to_decimal(value, &temp);
  ck_assert_int_eq(result, 1);
  s21_decimal zero = {{0, 0, 0, 0}};
  ck_assert_int_eq(s21_is_equal(temp, zero), 1);
}
END_TEST

Suite *s21_suite_from_float_to_decimal(void) {
  Suite *suite = suite_create("s21_suite_from_float_to_decimal");
  TCase *test_case = tcase_create("Test case");
  tcase_add_test(test_case, test1);
  tcase_add_test(test_case, test2);
  tcase_add_test(test_case, test3);
  tcase_add_test(test_case, test4);
  tcase_add_test(test_case, test5);
  tcase_add_test(test_case, test6);
  tcase_add_test(test_case, test7);
  tcase_add_test(test_case, test8);
  tcase_add_test(test_case, test9);
  tcase_add_test(test_case, test10);
  tcase_add_test(test_case, test11);
  tcase_add_test(test_case, test12);
  tcase_add_test(test_case, test13);
  suite_add_tcase(suite, test_case);
  return suite;
}