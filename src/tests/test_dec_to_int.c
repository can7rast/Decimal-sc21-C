#include "tests.h"

START_TEST(test1) {
  s21_decimal src = {{123, 0, 0, 0}};
  int a = 0;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, 123);
}
END_TEST

START_TEST(test2) {
  s21_decimal src = {{0, 0, 0, 0}};
  int a = 213;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, 0);
}
END_TEST

START_TEST(test3) {
  s21_decimal src = {{1, 0, 0, 0}};
  int a = 0;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, 1);
}
END_TEST

START_TEST(test4) {
  s21_decimal src = {{1, 0, 0, 0}};
  set_sign(&src, 1);
  int a = 0;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, -1);
}
END_TEST

START_TEST(test5) {
  s21_decimal src = {{123, 0, 0, 0}};
  set_sign(&src, 1);
  int a = 0;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, -123);
}
END_TEST

START_TEST(test6) {
  s21_decimal src = {{2147483647, 0, 0, 0}};
  int a = 0;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, 2147483647);
}
END_TEST

START_TEST(test7) {
  s21_decimal src = {{-2147483648, 0, 0, 0}};
  set_sign(&src, 1);
  int a = 0;
  s21_from_decimal_to_int(src, &a);
  ck_assert_int_eq(a, -2147483648);
}
END_TEST

START_TEST(test8) {
  s21_decimal src = {{1534, 0, 0, 0}};
  set_exp(&src, 1);
  int dst = 123;
  s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(dst, 153);
}
END_TEST

START_TEST(test9) {
  s21_decimal src = {{1534, 0, 0, 0}};
  set_exp(&src, 1);
  int dst = 123;
  set_sign(&src, 1);
  s21_from_decimal_to_int(src, &dst);
  ck_assert_int_eq(dst, -153);
}
END_TEST

Suite *s21_suite_from_decimal_to_int(void) {
  Suite *suite = suite_create("s21_suite_from_decimal_to_int");
  TCase *tc = tcase_create("Test case");
  tcase_add_test(tc, test1);
  tcase_add_test(tc, test2);
  tcase_add_test(tc, test3);
  tcase_add_test(tc, test4);
  tcase_add_test(tc, test5);
  tcase_add_test(tc, test6);
  tcase_add_test(tc, test7);
  tcase_add_test(tc, test8);
  tcase_add_test(tc, test9);
  suite_add_tcase(suite, tc);
  return suite;
}