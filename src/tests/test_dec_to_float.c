#include <float.h>

#include "tests.h"

START_TEST(test1) {
  s21_decimal src = {{125, 0, 0, 0}};
  set_exp(&src, 2);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 1.25);
}
END_TEST

START_TEST(test2) {
  s21_decimal src = {{125, 0, 0, 0}};
  set_exp(&src, 2);
  set_sign(&src, 1);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, -1.25);
}
END_TEST

START_TEST(test3) {
  s21_decimal src = {{42, 0, 0, 0}};
  set_exp(&src, 0);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 42.0);
}
END_TEST

START_TEST(test4) {
  s21_decimal src = {{0, 0, 0, 0}};
  set_exp(&src, 0);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 0.0);
}
END_TEST

START_TEST(test5) {
  s21_decimal src = {{1234567, 0, 0, 0}};
  set_exp(&src, 0);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq(dst, 1234567.0);
}
END_TEST

START_TEST(test6) {
  s21_decimal src = {{1175494, 0, 0, 0}};
  set_exp(&src, 44);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test7) {
  s21_decimal src = {{34028235, 0, 0, 0}};
  set_exp(&src, -32);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test8) {
  s21_decimal src = {{123456789, 0, 0, 0}};
  set_exp(&src, 7);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  ck_assert_float_eq_tol(dst, 12.345679, 1e-6);
}
END_TEST

START_TEST(test9) {
  s21_decimal src = {{34028235, 0, 0, 0}};
  set_exp(&src, -32);
  set_sign(&src, 1);
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 1);
}
END_TEST

START_TEST(test10) {
  s21_decimal src = {{0xFFFFFFFF, 0xFFFFFFFF, 0xFFFFFFFF, 0}};
  float dst = 0.0;
  int result = s21_from_decimal_to_float(src, &dst);
  ck_assert_int_eq(result, 0);
  int ok = fabsl(MAX_DECIMAL - dst) < 1e-7;
  ck_assert_int_eq(ok, 1);
}
END_TEST

Suite *s21_suite_from_decimal_to_float(void) {
  Suite *s = suite_create("s21_suite_from_decimal_to_float");
  TCase *tc_core = tcase_create("Core");

  tcase_add_test(tc_core, test1);
  tcase_add_test(tc_core, test2);
  tcase_add_test(tc_core, test3);
  tcase_add_test(tc_core, test4);
  tcase_add_test(tc_core, test5);
  tcase_add_test(tc_core, test6);
  tcase_add_test(tc_core, test7);
  tcase_add_test(tc_core, test8);
  tcase_add_test(tc_core, test9);
  tcase_add_test(tc_core, test10);

  suite_add_tcase(s, tc_core);
  return s;
}