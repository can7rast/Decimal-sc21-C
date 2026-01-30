#include "tests.h"

START_TEST(test1) {
  int src = -2147483648;
  s21_decimal r;
  s21_from_int_to_decimal(src, &r);
  int temp = 0;
  s21_from_decimal_to_int(r, &temp);
  int ok = temp == src;

  ck_assert_int_eq(ok, 1);
}

START_TEST(test2) {
  int src = 0;
  s21_decimal r;
  int temp;
  s21_from_int_to_decimal(src, &r);
  s21_from_decimal_to_int(r, &temp);
  int ok = (temp == src);

  ck_assert_int_eq(ok, 1);
}

START_TEST(test3) {
  int src = 2147483647;
  s21_decimal r;
  int temp;
  s21_from_int_to_decimal(src, &r);
  s21_from_decimal_to_int(r, &temp);
  int ok = (temp == src);

  ck_assert_int_eq(ok, 1);
}

START_TEST(test4) {
  int src = 213213;
  s21_decimal r;
  int temp;
  s21_from_int_to_decimal(src, &r);
  s21_from_decimal_to_int(r, &temp);
  int ok = (temp == src);

  ck_assert_int_eq(ok, 1);
}

START_TEST(test5) {
  int src = -123212;
  s21_decimal r;
  int temp;
  s21_from_int_to_decimal(src, &r);
  s21_from_decimal_to_int(r, &temp);
  int ok = (temp == src);

  ck_assert_int_eq(ok, 1);
}

START_TEST(test6) {
  int src = -1;
  s21_decimal r;
  int temp;
  s21_from_int_to_decimal(src, &r);
  s21_from_decimal_to_int(r, &temp);
  int ok = (temp == src);

  ck_assert_int_eq(ok, 1);
}

START_TEST(test7) {
  int src = -2313213;
  s21_decimal r;
  int temp;
  s21_from_int_to_decimal(src, &r);
  s21_from_decimal_to_int(r, &temp);
  int ok = (temp == src);

  ck_assert_int_eq(ok, 1);
}

Suite *s21_suite_from_int_to_decimal(void) {
  Suite *suite = suite_create("s21_suite_from_int_to_decimal");
  TCase *tc = tcase_create("Test case");
  tcase_add_test(tc, test1);
  tcase_add_test(tc, test2);
  tcase_add_test(tc, test3);
  tcase_add_test(tc, test4);
  tcase_add_test(tc, test5);
  tcase_add_test(tc, test6);
  tcase_add_test(tc, test7);
  suite_add_tcase(suite, tc);
  return suite;
}