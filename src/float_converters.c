#include "s21_decimal.h"

typedef union {
  int u;
  float f;
} floatbits;

int s21_from_float_to_decimal(float src, s21_decimal *dst) {
  memset(dst, 0, sizeof(s21_decimal));
  int error = 0;
  if (isinf(src) || isnan(src) || (fabsf(src) > MAX_DECIMAL)) {
    error = 1;
  } else {
    if (src != 0) {
      int sign = *(int *)&src >> 31;

      int exp = ((*(int *)&src & ~0x80000000) >> 23) - 127;

      double temp = (double)fabs(src);
      int e = 0;

      for (; e < 28 && (int)temp / (int)pow(2, 21) == 0; temp *= 10, e++) {
      }
      temp = round(temp);
      if (e <= 28 && (exp > -94 && exp < 96)) {
        floatbits mant = {0};
        temp = (float)temp;
        for (; fmod(temp, 10) == 0 && e > 0; e--, temp /= 10) {
        }
        mant.f = temp;
        exp = ((*(int *)&mant.f & ~0x80000000) >> 23) - 127;
        dst->bits[exp / 32] |= 1 << exp % 32;
        for (int i = exp - 1, j = 22; j >= 0; i--, j--)
          if ((mant.u & (1 << j)) != 0) dst->bits[i / 32] |= 1 << i % 32;
        dst->bits[3] = (sign << 31) | (e << 16);
      }
    }
  }
  return error;
}

int s21_from_decimal_to_float(s21_decimal src, float *dst) {
  int error = 0;

  int sign = get_sign(src);
  int scale = get_exp(src);

  if (scale > 28 || scale < 0) {
    error = 1;
  }

  if (!error) {
    long double temp = 0;
    for (int i = 0; i < 96; i++) {
      temp += pow(2, i) * get_bit(src.bits[i / 32], i % 32);
    }
    if (scale) {
      for (int i = scale; i > 0; i--) {
        temp /= 10.0;
      }
    }
    *dst = (float)temp;
    if (sign) *dst = -*dst;
  }

  return error;
}