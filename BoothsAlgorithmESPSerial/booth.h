// Booth's multiplication on fixed-width registers, as the hardware does it.
// No Arduino code in here, so the same file is tested on a computer.
#pragma once
#include <stdint.h>

constexpr uint8_t BOOTH_MIN_BITS = 2, BOOTH_MAX_BITS = 16;

struct BoothStep {
  uint8_t number;
  char action;  // 'S' for A = A - M, 'A' for A = A + M, '-' for shift only
  uint32_t a, q;
  uint8_t q1;
};

inline bool boothFits(int32_t value, uint8_t bits) {
  const int32_t half = (int32_t)1 << (bits - 1);
  return value >= -half && value < half;
}

inline int32_t boothSigned(uint32_t value, uint8_t bits) {
  const uint32_t sign = (uint32_t)1 << (bits - 1);
  return (int32_t)(value ^ sign) - (int32_t)sign;
}

// Calls onStep after every cycle and returns the signed product.
// A and M carry one guard bit: without it, -M overflows for the most negative number.
template <typename OnStep>
int32_t boothMultiply(int32_t multiplicand, int32_t multiplier, uint8_t bits, OnStep onStep) {
  const uint8_t wide = bits + 1;
  const uint32_t maskA = ((uint32_t)1 << wide) - 1, maskQ = ((uint32_t)1 << bits) - 1;
  const uint32_t signA = (uint32_t)1 << (wide - 1);
  const uint32_t m = (uint32_t)multiplicand & maskA;
  uint32_t a = 0, q = (uint32_t)multiplier & maskQ;
  uint8_t q1 = 0;

  for (uint8_t step = 1; step <= bits; step++) {
    const uint8_t q0 = q & 1;
    char action = '-';
    if (q0 == 1 && q1 == 0) {
      a = (a - m) & maskA;
      action = 'S';
    } else if (q0 == 0 && q1 == 1) {
      a = (a + m) & maskA;
      action = 'A';
    }
    // Arithmetic shift right across A, Q and Q-1.
    q1 = q0;
    q = (q >> 1) | ((a & 1) << (bits - 1));
    a = (a >> 1) | (a & signA);
    onStep(BoothStep{step, action, a, q, q1});
  }
  return boothSigned(a, wide) * ((int32_t)1 << bits) + (int32_t)q;
}
