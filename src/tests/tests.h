#ifndef S21_TESTS_H
#define S21_TESTS_H

#include <check.h>

#include "../s21_decimal.h"

// arithmetic functions
Suite* s21_suite_add(void);
Suite* s21_suite_sub(void);
Suite* s21_suite_mul(void);
Suite* s21_suite_div(void);

// comparision functions
Suite* s21_suite_is_less(void);
Suite* s21_suite_is_less_or_equal(void);
Suite* s21_suite_is_greater(void);
Suite* s21_suite_is_greater_or_equal(void);
Suite* s21_suite_is_equal(void);
Suite* s21_suite_is_not_equal(void);

// converter functions
Suite* s21_suite_from_int_to_decimal(void);
Suite* s21_suite_from_decimal_to_int(void);
Suite* s21_suite_from_float_to_decimal(void);
Suite* s21_suite_from_decimal_to_float(void);

// other functions
Suite* s21_suite_floor(void);
Suite* s21_suite_round(void);
Suite* s21_suite_truncate(void);
Suite* s21_suite_negate(void);
#endif