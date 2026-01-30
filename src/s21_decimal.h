#ifndef S21_DECIMAL_H
#define S21_DECIMAL_H

#include <float.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

typedef struct {
  unsigned int bits[4];
} s21_decimal;

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_mul(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);
int s21_div(s21_decimal value_1, s21_decimal value_2, s21_decimal *result);

int s21_is_less(s21_decimal, s21_decimal);
int s21_is_less_or_equal(s21_decimal, s21_decimal);
int s21_is_greater(s21_decimal, s21_decimal);
int s21_is_greater_or_equal(s21_decimal, s21_decimal);
int s21_is_equal(s21_decimal, s21_decimal);
int s21_is_not_equal(s21_decimal, s21_decimal);

int s21_from_int_to_decimal(int src, s21_decimal *dst);
int s21_from_float_to_decimal(float src, s21_decimal *dst);
int s21_from_decimal_to_int(s21_decimal src, int *dst);
int s21_from_decimal_to_float(s21_decimal src, float *dst);

int s21_floor(s21_decimal value, s21_decimal *result);
int s21_round(s21_decimal value, s21_decimal *result);
int s21_truncate(s21_decimal value, s21_decimal *result);
int s21_negate(s21_decimal value, s21_decimal *result);

int get_bit(unsigned int bit, int index);
int get_bit_dec(unsigned int *decimal, int index);
int get_exp(s21_decimal decimal);
int get_sign(s21_decimal decimal);

void set_bit(unsigned int *bit, int index, int change);
void set_bit_dec(unsigned int *bit, int index, int change);
void set_exp(s21_decimal *decimal, int new_exp);
void set_sign(s21_decimal *decimal, int change);

void big_decimal_multiply_by_10(unsigned int *value);
void big_decimal_divide_by_10(unsigned int *bits);
int big_decimal_last_digit(const unsigned int *bits);
int normalization(unsigned int *value_1, unsigned int *value_2, int exp_1,
                  int exp_2);
void bank_round(unsigned int *bits);

void add_big_decimal(const unsigned int *value_1, const unsigned int *value_2,
                     unsigned int *result);
void sub_big_decimal(unsigned int *value_1, unsigned int *value_2,
                     unsigned int *result);
void div_big_decimal(unsigned int *value1, unsigned int *value2,
                     unsigned int *result, unsigned int *remainder);

int convert_big_to_decimal(unsigned int *temp_result, s21_decimal *result);
int is_greater_abs(unsigned int *value_1, unsigned int *value_2);
int is_greater_or_equal_abs(unsigned int *value_1, unsigned int *value_2);
int is_zero(s21_decimal value);
int is_zero_big_dec(unsigned int *value);
void shift_left_big_dec(unsigned int *value, int bit);
int div_for_floor(unsigned int *bits, int exp);
void div_by_power_10(unsigned int *bits, int exp, int *rem);

#define MAX_DECIMAL 79228162514264337593543950335.L
#define MAX_INT 2147483647
#define MIN_INT -2147483648
#endif