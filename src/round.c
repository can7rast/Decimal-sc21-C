#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  int flag = 0;
  if (result == NULL)
    flag = 1;
  else {
    for (int i = 0; i < 4; i++) result->bits[i] = 0;
    int sign = get_sign(value);
    int exp = get_exp(value);
    int f = 0;
    unsigned int mantissa[6] = {0};
    mantissa[0] = value.bits[0];
    mantissa[1] = value.bits[1];
    mantissa[2] = value.bits[2];
    unsigned int one[6] = {1, 0, 0, 0, 0, 0};

    if (exp == 0) {
      *result = value;
    } else {
      f = div_for_floor(mantissa, exp);
      unsigned int temp_res[6] = {0};
      if (f && sign)
        add_big_decimal(mantissa, one, temp_res);
      else {
        for (int i = 0; i < 6; i++) temp_res[i] = mantissa[i];
      }
      set_sign(result, sign);
      set_exp(result, 0);
      if (convert_big_to_decimal(temp_res, result)) flag = 1;
    }
  }
  return flag;
}

int s21_round(s21_decimal value, s21_decimal *result) {
  int flag = 0;
  if (result == NULL)
    flag = 1;
  else {
    for (int i = 0; i < 4; i++) result->bits[i] = 0;

    unsigned int one[6] = {1, 0, 0, 0, 0, 0};
    int sign = get_sign(value);
    int exp = get_exp(value);
    unsigned int mantissa[6] = {0};
    mantissa[0] = value.bits[0];
    mantissa[1] = value.bits[1];
    mantissa[2] = value.bits[2];
    int new_rem = 0;

    if (exp == 0) {
      *result = value;
    } else {
      div_by_power_10(mantissa, exp, &new_rem);
      unsigned int temp_res[6] = {0};

      if (new_rem >= 5)
        add_big_decimal(mantissa, one, temp_res);
      else {
        for (int i = 0; i < 6; i++) temp_res[i] = mantissa[i];
      }
      set_sign(result, sign);
      set_exp(result, 0);
      if (convert_big_to_decimal(temp_res, result)) flag = 1;
    }
  }
  return flag;
}

int s21_truncate(s21_decimal value, s21_decimal *result) {
  int exp = get_exp(value);
  int flag = 0;
  if (result == NULL)
    flag = 1;
  else {
    for (int i = 0; i < 4; i++) result->bits[i] = 0;
    unsigned int bits[6] = {0};
    bits[0] = value.bits[0];
    bits[1] = value.bits[1];
    bits[2] = value.bits[2];
    for (int i = 0; i < exp; i++) big_decimal_divide_by_10(bits);
    if (convert_big_to_decimal(bits, result)) flag = 1;
    set_exp(result, 0);
    set_sign(result, get_sign(value));
  }
  return flag;
}

int s21_negate(s21_decimal value, s21_decimal *result) {
  int flag = 0;
  if (result == NULL)
    flag = 1;
  else {
    for (int i = 0; i < 4; i++) result->bits[i] = 0;
    int sign = get_sign(value);
    set_sign(&value, (!sign) ? 1 : 0);
    *result = value;
  }
  return flag;
}