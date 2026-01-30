#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error = 0;
  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);

  if (sign1 == 0 && sign2 == 1) {  // + -
    set_sign(&value_2, 0);
    error = s21_sub(value_1, value_2, result);
  } else if (sign1 == 1 && sign2 == 0) {  // - +
    set_sign(&value_1, 0);
    error = s21_sub(value_2, value_1, result);
  } else {
    unsigned int temp_value1[6] = {0}, temp_value2[6] = {0},
                 temp_result[6] = {0};
    for (int i = 0; i < 3; i++) {
      temp_value1[i] = value_1.bits[i];
      temp_value2[i] = value_2.bits[i];
    }
    int exp = normalization(temp_value1, temp_value2, get_exp(value_1),
                            get_exp(value_2));

    for (int i = 0; i < 4; i++) result->bits[i] = 0;
    set_exp(result, exp);
    if (get_sign(value_1) == 1 && get_sign(value_2) == 1)  // - -
      set_sign(result, 1);

    add_big_decimal(temp_value1, temp_value2, temp_result);  // + +
    error = convert_big_to_decimal(temp_result, result);
  }
  return error;
}

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error = 0;
  int sign1 = get_sign(value_1);
  int sign2 = get_sign(value_2);
  for (int i = 0; i < 4; i++) result->bits[i] = 0;

  if (sign1 == 0 && sign2 == 1) {  // + -
    set_sign(&value_2, 0);
    error = s21_add(value_1, value_2, result);
  } else if (sign1 == 1 && sign2 == 0) {  // - +
    set_sign(&value_1, 0);
    error = s21_add(value_1, value_2, result);
    set_sign(result, 1);
  } else {
    unsigned int temp_value1[6] = {0}, temp_value2[6] = {0},
                 temp_result[6] = {0};
    for (int i = 0; i < 3; i++) {
      temp_value1[i] = value_1.bits[i];
      temp_value2[i] = value_2.bits[i];
    }
    int exp = normalization(temp_value1, temp_value2, get_exp(value_1),
                            get_exp(value_2));
    set_exp(result, exp);

    if (sign1 == 0 && sign2 == 0) {  // + +
      if (is_greater_abs(temp_value1, temp_value2)) {
        sub_big_decimal(temp_value1, temp_value2, temp_result);
      } else {
        sub_big_decimal(temp_value2, temp_value1, temp_result);
        set_sign(result, 1);
      }
    } else if (sign1 == 1 && sign2 == 1) {  // - -
      if (is_greater_abs(temp_value1, temp_value2)) {
        sub_big_decimal(temp_value1, temp_value2, temp_result);
        set_sign(result, 1);
      } else
        sub_big_decimal(temp_value2, temp_value1, temp_result);
    }

    error = convert_big_to_decimal(temp_result, result);
  }
  return error;
}

int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  for (int i = 0; i < 4; i++) result->bits[i] = 0;
  set_exp(result, get_exp(value_1) + get_exp(value_2));
  if (get_sign(value_1) != get_sign(value_2)) set_sign(result, 1);

  unsigned int temp_result[6] = {0};
  for (int i = 0; i < 3; i++) {
    for (int j = 0; j < 3; j++) {
      unsigned long long temp = (unsigned long long)value_1.bits[i] *
                                (unsigned long long)value_2.bits[j];
      unsigned long long sum = (unsigned long long)temp_result[i + j] + temp;

      temp_result[i + j] = sum & 0xFFFFFFFF;
      temp_result[i + j + 1] += (sum >> 32);
    }
  }

  int error = convert_big_to_decimal(temp_result, result);
  return error;
}

int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  int error = 0;
  for (int i = 0; i < 4; i++) result->bits[i] = 0;
  if (get_sign(value_1) != get_sign(value_2)) set_sign(result, 1);

  if (!is_zero(value_1) && !is_zero(value_2)) {
    unsigned int temp_value1[6] = {0}, temp_value2[6] = {0},
                 temp_value3[6] = {0}, temp_result[6] = {0}, remainder[6] = {0},
                 temp_diff_sum[6] = {0};
    for (int i = 0; i < 3; i++) {
      temp_value1[i] = value_1.bits[i];
      temp_value2[i] = value_2.bits[i];
    }

    while (!is_greater_or_equal_abs(temp_value1, temp_value2)) {
      big_decimal_multiply_by_10(temp_value1);
      set_exp(&value_1, get_exp(value_1) + 1);
    }

    if (get_exp(value_1) < get_exp(value_2)) {
      while (get_exp(value_2) != 0) {
        big_decimal_multiply_by_10(temp_value1);
        set_exp(&value_2, get_exp(value_2) - 1);
      }
    }
    set_exp(result, get_exp(value_1) - get_exp(value_2));

    div_big_decimal(temp_value1, temp_value2, temp_result, remainder);

    while (!is_zero_big_dec(remainder) && get_bit(temp_result[5], 31) != 1) {
      big_decimal_multiply_by_10(remainder);
      for (int i = 0; i < 6; i++) {
        temp_value1[i] = remainder[i];
        remainder[i] = 0;
        temp_value3[i] = 0;
      }
      div_big_decimal(temp_value1, temp_value2, temp_value3, remainder);
      big_decimal_multiply_by_10(temp_result);
      add_big_decimal(temp_result, temp_value3, temp_diff_sum);
      for (int i = 0; i < 6; i++) {
        temp_result[i] = temp_diff_sum[i];
        temp_diff_sum[i] = 0;
      }
      set_exp(result, get_exp(*result) + 1);
    }

    error = convert_big_to_decimal(temp_result, result);
  } else if (is_zero(value_2))
    error = 3;
  return error;
}