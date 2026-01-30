#include "s21_decimal.h"

int s21_is_less(s21_decimal value_1, s21_decimal value_2) {
  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  int flag = 1;
  if (sign1 != sign2) {
    if (sign1 == 0 && sign2 == 1) flag = 0;
    if (is_zero(value_1) && is_zero(value_2)) flag = 0;
  } else {
    unsigned int temp_value1[6] = {0}, temp_value2[6] = {0};
    for (int i = 0; i < 3; i++) {
      temp_value1[i] = value_1.bits[i];
      temp_value2[i] = value_2.bits[i];
    }
    normalization(temp_value1, temp_value2, get_exp(value_1), get_exp(value_2));
    if (!sign1 && !sign2)
      flag = !is_greater_or_equal_abs(temp_value1, temp_value2);
    else
      flag = !is_greater_or_equal_abs(temp_value2, temp_value1);
  }
  return flag;
}

int s21_is_less_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return (s21_is_less(value_1, value_2) || s21_is_equal(value_1, value_2));
}

int s21_is_greater(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_less_or_equal(value_1, value_2);
}

int s21_is_greater_or_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_less(value_1, value_2);
}

int s21_is_equal(s21_decimal value_1, s21_decimal value_2) {
  int flag = 1;
  for (int i = 3; i >= 0 && flag; i--)
    if (value_1.bits[i] != value_2.bits[i]) flag = 0;
  if (is_zero(value_1) && is_zero(value_2)) flag = 1;
  return flag;
}

int s21_is_not_equal(s21_decimal value_1, s21_decimal value_2) {
  return !s21_is_equal(value_1, value_2);
}