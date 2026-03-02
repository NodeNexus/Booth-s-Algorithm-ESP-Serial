// Checks every pair of inputs for widths up to 8 bits, plus the 16-bit corners.
#include <cstdio>
#include <initializer_list>
#include "../BoothsAlgorithmESPSerial/booth.h"

int main() {
  long checked = 0, wrong = 0;
  auto check = [&](long m, long q, int bits) {
    int steps = 0;
    const long got = boothMultiply(m, q, bits, [&](const BoothStep &) { steps++; });
    checked++;
    if (got != m * q || steps != bits) {
      if (wrong++ < 5) std::printf("%ld x %ld in %d bits gave %ld after %d steps\n", m, q, bits, got, steps);
    }
  };
  for (int bits = 2; bits <= 8; bits++) {
    const long half = 1L << (bits - 1);
    for (long m = -half; m < half; m++)
      for (long q = -half; q < half; q++) check(m, q, bits);
  }
  for (long m : {-32768L, -1L, 0L, 1L, 32767L})
    for (long q : {-32768L, -1L, 0L, 1L, 32767L}) check(m, q, 16);
  if (boothFits(128, 8) || !boothFits(-128, 8)) wrong++;
  std::printf("%ld products checked, %ld wrong\n", checked, wrong);
  return wrong ? 1 : 0;
}
