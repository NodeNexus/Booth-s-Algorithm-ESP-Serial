/*
 * Booth's algorithm on an ESP8266, one step at a time over serial.
 * Type two whole numbers and, if you like, a register width: "7 -3" or "7 -3 5".
 */
#include "booth.h"

constexpr uint8_t DEFAULT_BITS = 8;

void printBinary(uint32_t value, uint8_t bits) {
  for (int8_t i = bits - 1; i >= 0; i--) Serial.print((value >> i) & 1);
}

void printRow(const BoothStep &step, uint8_t bits) {
  Serial.printf("%4u  ", step.number);
  printBinary(step.a, bits + 1);
  Serial.print("  ");
  printBinary(step.q, bits);
  Serial.printf("   %u   %s\n", step.q1,
                step.action == 'S' ? "10: A = A - M, shift" : step.action == 'A' ? "01: A = A + M, shift" : "shift");
}

void multiply(long multiplicand, long multiplier, long bits) {
  if (bits < BOOTH_MIN_BITS || bits > BOOTH_MAX_BITS) {
    Serial.printf("Choose a width from %u to %u bits.\n", BOOTH_MIN_BITS, BOOTH_MAX_BITS);
    return;
  }
  if (!boothFits(multiplicand, bits) || !boothFits(multiplier, bits)) {
    const long half = 1L << (bits - 1);
    Serial.printf("With %ld bits both numbers must be from %ld to %ld.\n", bits, -half, half - 1);
    return;
  }
  Serial.printf("\nM = %ld, Q = %ld, %ld bits (A has one guard bit)\n", multiplicand, multiplier, bits);
  Serial.println("Step  A, Q, Q-1 after the shift, and what was done");
  const long result = boothMultiply(multiplicand, multiplier, bits, [bits](const BoothStep &step) { printRow(step, bits); });
  Serial.printf("Result: %ld\n", result);
}

void setup() {
  Serial.begin(115200);
  Serial.println("\nBooth's algorithm. Type two numbers, for example: 7 -3");
}

void loop() {
  if (!Serial.available()) return;
  const String line = Serial.readStringUntil('\n');
  long multiplicand, multiplier, bits = DEFAULT_BITS;
  if (sscanf(line.c_str(), "%ld %ld %ld", &multiplicand, &multiplier, &bits) >= 2) multiply(multiplicand, multiplier, bits);
  else if (line.length() > 1) Serial.println("Type two whole numbers, for example: 7 -3");
}
