#include "s21_decimal.h"

int get_bit(unsigned int bit, int index) { return (bit >> index) & 1; }

int get_bit_dec(unsigned int *value, int index) {
  int num_bit = index / 32;
  int num_elem = index % 32;
  return get_bit(value[num_bit], num_elem);
}

int get_exp(s21_decimal decimal) {
  return (decimal.bits[3] >> 16) & 0b11111111;
}

int get_sign(s21_decimal decimal) { return get_bit(decimal.bits[3], 31); }

void set_bit(unsigned int *bit, int index, int change) {
  if (change == 1) {
    (*bit) = (*bit) | (1U << index);
  } else {
    (*bit) = (*bit) & ~(1U << index);
  }
}

void set_bit_dec(unsigned int *bit, int index, int change) {
  int num_bit = index / 32;
  int num_elem = index % 32;
  set_bit(&bit[num_bit], num_elem, change);
}

void set_exp(s21_decimal *decimal, int new_exp) {
  decimal->bits[3] = decimal->bits[3] & ~(0xFF << 16);
  decimal->bits[3] = decimal->bits[3] | new_exp << 16;
}

void set_sign(s21_decimal *decimal, int change) {
  set_bit(&(decimal->bits[3]), 31, change);
}

void big_decimal_multiply_by_10(unsigned int *value) {
  unsigned long long carry = 0;
  for (int i = 0; i < 6; i++) {
    unsigned long long temp = (unsigned long long)value[i] * 10 + carry;
    value[i] = (unsigned int)(temp & 0xFFFFFFFF);
    carry = temp >> 32;
  }
}

void big_decimal_divide_by_10(unsigned int *bits) {
  unsigned long long remainder = 0;
  for (int i = 5; i >= 0; i--) {
    unsigned long long temp = (unsigned long long)bits[i] + (remainder << 32);
    remainder = temp % 10;
    bits[i] = (unsigned int)(temp / 10);
  }
}

int big_decimal_last_digit(const unsigned int *bits) {
  unsigned long long remainder = 0;
  for (int i = 5; i >= 0; i--) {
    unsigned long long temp = (unsigned long long)bits[i] + (remainder << 32);
    remainder = temp % 10;
  }
  return (int)remainder;
}

int normalization(unsigned int *value_1, unsigned int *value_2, int exp_1,
                  int exp_2) {
  if (exp_1 < exp_2) {
    while (exp_1 != exp_2) {
      big_decimal_multiply_by_10(value_1);
      exp_1++;
    }
  } else if (exp_1 > exp_2) {
    while (exp_1 != exp_2) {
      big_decimal_multiply_by_10(value_2);
      exp_2++;
    }
  }
  return exp_1;
}

void bank_round(unsigned int *bits) {
  int num1 = big_decimal_last_digit(bits);
  big_decimal_divide_by_10(bits);
  int num2 = big_decimal_last_digit(bits);

  if (num1 > 5 || (num1 == 5 && (num2 % 2 != 0))) {
    int carry = 1;
    for (int i = 0; i < 6 && carry; i++) {
      unsigned long long temp = (unsigned long long)bits[i] + carry;
      bits[i] = (unsigned int)temp;
      carry = (temp >> 32);
    }
  }
}

void add_big_decimal(const unsigned int *value_1, const unsigned int *value_2,
                     unsigned int *result) {
  int carry = 0;
  for (int i = 0; i < 6; i++)
    for (int j = 0; j < 32; j++) {
      int sum = get_bit(value_1[i], j) + get_bit(value_2[i], j) + carry;

      if (sum < 2)
        carry = 0;
      else
        carry = 1;

      set_bit(&result[i], j, sum & 1);
    }
}

int convert_big_to_decimal(unsigned int *temp_result, s21_decimal *result) {
  int error = 0;
  if (get_exp(*result) <= 28 && !temp_result[3] && !temp_result[4] &&
      !temp_result[5])
    for (int i = 0; i < 3; i++) result->bits[i] = temp_result[i];
  else {
    int flag = 1;
    while (get_exp(*result) > 0 && flag) {
      bank_round(temp_result);
      set_exp(result, get_exp(*result) - 1);
      if (get_exp(*result) <= 28 && !temp_result[3] && !temp_result[4] &&
          !temp_result[5])
        flag = 0;
    }
    if (flag)
      error = get_sign(*result) == 0 ? 1 : 2;
    else
      for (int i = 0; i < 3; i++) result->bits[i] = temp_result[i];
  }
  return error;
}

int is_greater_abs(unsigned int *value_1, unsigned int *value_2) {
  int flag = 1;
  long long num = 0;
  for (int i = 5; i >= 0 && flag; i--) {
    num = (long long)value_1[i] - (long long)value_2[i];
    if (num != 0) flag = 0;
  }
  return num > 0;
}

int is_greater_or_equal_abs(unsigned int *value_1, unsigned int *value_2) {
  int flag = 1;
  long long num = 0;
  for (int i = 5; i >= 0 && flag; i--) {
    num = (long long)value_1[i] - (long long)value_2[i];
    if (num != 0) flag = 0;
  }
  return num >= 0;
}

void sub_big_decimal(unsigned int *value_1, unsigned int *value_2,
                     unsigned int *result) {
  for (int i = 0; i < 192; i++) {
    int sub = get_bit_dec(value_1, i) - get_bit_dec(value_2, i);

    if (sub < 0) {
      int j = i;
      while (j < 192 && get_bit_dec(value_1, j) != 1) {
        set_bit_dec(value_1, j, 1);
        j++;
      }
      set_bit_dec(value_1, j, 0);
      sub = 1;
    }

    set_bit_dec(result, i, sub);
  }
}

int is_zero(s21_decimal value) {
  int flag = 1;
  for (int i = 0; i < 3 && flag; i++)
    if (value.bits[i] != 0) flag = 0;
  return flag;
}

int is_zero_big_dec(unsigned int *value) {
  int flag = 1;
  for (int i = 0; i < 6 && flag; i++)
    if (value[i] != 0) flag = 0;
  return flag;
}

void shift_left_big_dec(unsigned int *value, int bit) {
  for (int i = 191; i > 0; i--)
    set_bit_dec(value, i, get_bit_dec(value, i - 1));
  set_bit_dec(value, 0, bit);
}

void div_big_decimal(unsigned int *value1, unsigned int *value2,
                     unsigned int *result, unsigned int *remainder) {
  unsigned int temp[6] = {0};
  for (int i = 191; i >= 0; i--) {
    shift_left_big_dec(remainder, get_bit_dec(value1, i));
    if (is_greater_or_equal_abs(remainder, value2)) {
      set_bit_dec(result, i, 1);
      sub_big_decimal(remainder, value2, temp);
      for (int i = 0; i < 6; i++) {
        remainder[i] = temp[i];
        temp[i] = 0;
      }
    }
  }
}

void div_by_power_10(unsigned int *bits, int exp, int *rem) {
  for (int i = 0; i < exp - 1; i++) big_decimal_divide_by_10(bits);
  (*rem) = big_decimal_last_digit(bits);
  big_decimal_divide_by_10(bits);
}

int div_for_floor(unsigned int *bits, int exp) {
  int new_rem = 0;
  int flag = 0;
  for (int i = 0; i < exp; i++) {
    new_rem = big_decimal_last_digit(bits);
    big_decimal_divide_by_10(bits);
    if ((new_rem) != 0) flag = 1;
  }
  return flag;
}