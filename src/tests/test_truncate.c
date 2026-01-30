#include "tests.h"

START_TEST(test_1) {
  s21_decimal first = {{196008, 0, 0, 2147680256}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 196);
}
END_TEST

START_TEST(test_2) {
  s21_decimal first = {{196608, 0, 0, 2147680256}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 196);
}
END_TEST

START_TEST(test_3) {
  s21_decimal first = {{196000, 0, 0, 2147680256}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 196);
}
END_TEST

START_TEST(test_4) {
  s21_decimal first = {{196008, 0, 0, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 196);
}
END_TEST

START_TEST(test_5) {
  s21_decimal first = {{196608, 0, 0, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 196);
}
END_TEST

START_TEST(test_6) {
  s21_decimal first = {{196000, 0, 0, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 196);
}
END_TEST

START_TEST(test_7) {
  s21_decimal first = {{196000, 11, 0, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 47244836);
}
END_TEST

START_TEST(test_8) {
  s21_decimal first = {{196600, 11, 0, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 47244836);
}
END_TEST

START_TEST(test_9) {
  s21_decimal first = {{196008, 11, 0, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 47244836);
}
END_TEST

START_TEST(test_10) {
  s21_decimal first = {{196008, 11, 12, 196608}};
  s21_decimal result;
  s21_truncate(first, &result);
  ck_assert_int_eq(result.bits[0], 2418066783);
}
END_TEST

Suite *s21_suite_truncate(void) {
  Suite *suite = suite_create("s21_suite_truncate");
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
  suite_add_tcase(suite, test_case);
  return suite;
}