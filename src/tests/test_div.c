#include "tests.h"

START_TEST(test_1) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000011111111111111111100000;
  first.bits[1] = 0b00000000000000000000000000000000;
  first.bits[2] = 0b00000000000000000000000000000000;
  first.bits[3] = 0b00000000000000000000000000000000;
  second.bits[0] = 0b00000000000000000000000000000000;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b00000000000000000000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 3);
}
END_TEST

START_TEST(test_2) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000000000111111111000000000;
  first.bits[1] = 0b00000000000000000000000000000000;
  first.bits[2] = 0b00000000000000000000000000000000;
  first.bits[3] = 0b00000000000000000000000000000000;
  second.bits[0] = 0b00000000000000000000000011100000;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b00000000000000000000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 0);
}
END_TEST

START_TEST(test_3) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b11111111111111111111111111111111;
  first.bits[1] = 0b11111111111111111111111111111111;
  first.bits[2] = 0b11111111111111111111111111111111;
  first.bits[3] = 0b00000000000000000000000000000000;
  second.bits[0] = 0b00000000000000000000000000000001;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b00000000000000010000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 1);
}
END_TEST

START_TEST(test_4) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b11111111111111111111111111111111;
  first.bits[1] = 0b11111111111111111111111111111111;
  first.bits[2] = 0b11111111111111111111111111111111;
  first.bits[3] = 0b00000000000000000000000000000000;
  second.bits[0] = 0b00000000000000000000000000000001;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b10000000000000010000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 2);
}
END_TEST

START_TEST(test_5) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000000000000000000000000000;
  first.bits[1] = 0b00000000000011111111111100000000;
  first.bits[2] = 0b00000000000011111000000000000000;
  first.bits[3] = 0b10000000000000111000000000000000;
  second.bits[0] = 0b00000011111111000000000000000000;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000001111100000000000000;
  second.bits[3] = 0b10000000000000110000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 0);
}
END_TEST

START_TEST(test_6) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000000000000000000000000000;
  first.bits[1] = 0b00000000000111111111110000000000;
  first.bits[2] = 0b00000000000000000011110000000000;
  first.bits[3] = 0b10000000000000011110000000000000;
  second.bits[0] = 0b00000010010001000100010000100001;
  second.bits[1] = 0b00001000000000100000000000100000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b00000000000000000000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 0);
}
END_TEST

START_TEST(test_7) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000000000000000000000000000;
  first.bits[1] = 0b00000000000000000000000000000000;
  first.bits[2] = 0b00000000000000111110000000000000;
  first.bits[3] = 0b00000000000111000000000000000000;
  second.bits[0] = 0b00000000000000000000000000000000;
  second.bits[1] = 0b00000000000011111110000000000000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b10000000000001001100000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 0);
}
END_TEST

START_TEST(test_8) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000000000001111100000000000;
  first.bits[1] = 0b00000000000000000000000000000000;
  first.bits[2] = 0b00000000000000000000000011110000;
  first.bits[3] = 0b00000000000000000000000000000000;
  second.bits[0] = 0b00000000000000000000000000000000;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000000000000000000000000;
  second.bits[3] = 0b10000000000000111000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 3);
}
END_TEST

START_TEST(test_9) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000000000000100100001000010001;
  first.bits[1] = 0b00000000000000000000000000000000;
  first.bits[2] = 0b00000000000000000001111100000000;
  first.bits[3] = 0b00000000000011110000000000000000;
  second.bits[0] = 0b00000000000000000000111111000000;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00000000000000011111000000000000;
  second.bits[3] = 0b00000000000000000000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 0);
}
END_TEST

START_TEST(test_10) {
  s21_decimal first;
  s21_decimal second;
  first.bits[0] = 0b00000001111000000000000000000000;
  first.bits[1] = 0b00000000000000000000000000000000;
  first.bits[2] = 0b00000000000000000000000000000000;
  first.bits[3] = 0b00000000000000000000000000000000;
  second.bits[0] = 0b00000111110000000000000000000000;
  second.bits[1] = 0b00000000000000000000000000000000;
  second.bits[2] = 0b00011110000000000000000000000000;
  second.bits[3] = 0b10000000000000000000000000000000;
  s21_decimal third;
  ck_assert_int_eq(s21_div(first, second, &third), 0);
}
END_TEST

Suite *s21_suite_div(void) {
  Suite *suite = suite_create("s21_suite_div");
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