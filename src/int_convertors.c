#include "s21_decimal.h"
int s21_from_int_to_decimal(int src, s21_decimal *dst) {
  int error = 1;
  if (dst != NULL) {
    error = 0;
    for (int i = 0; i < 4; i++) {
      dst->bits[i] = 0;
    }
    if (src < 0) {
      dst->bits[3] = 1 << 31;
      dst->bits[0] = (unsigned int)(-src);
    } else {
      dst->bits[0] = (unsigned int)src;
    }
  }
  return error;
}

int s21_from_decimal_to_int(s21_decimal src, int *dst) {
  int error = 1;
  if (!(src.bits[1] || src.bits[2])) {
    error = 0;
    unsigned int mant = src.bits[0];
    int sign = 1;
    if (src.bits[3] & (1 << 31)) {
      sign = -1;
    }
    double temp = (double)mant / (pow(10, get_exp(src)));
    temp *= sign;
    if (temp > MAX_INT || temp < MIN_INT) {
      error = 1;
    }

    if (!error) {
      *dst = (int)temp;
    }
  }

  return error;
}