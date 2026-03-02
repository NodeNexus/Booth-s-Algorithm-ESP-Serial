# Booth's algorithm

Type two numbers and watch them being multiplied the way a processor does it, one register step at a time.

**[Try it in your browser](https://nodenexus.github.io/Booth-s-Algorithm-ESP-Serial/)**

[![Booth's algorithm, shown in its browser demo](https://nodenexus.github.io/Booth-s-Algorithm-ESP-Serial/preview.png)](https://nodenexus.github.io/Booth-s-Algorithm-ESP-Serial/)

## What it does

- Multiplies two signed numbers with Booth's algorithm and prints every step.
- Shows the registers A, Q and Q₋₁ after each shift, and what was done.
- Works with 2 to 16 bits, 8 unless you say otherwise.
- Refuses numbers that do not fit the chosen width, and says which ones do.

## Parts

- ESP8266 board (NodeMCU or Wemos D1 mini)
- USB cable

## Build it

1. Open `BoothsAlgorithmESPSerial.ino` in the Arduino IDE, choose the board **NodeMCU 1.0** and upload.
2. Open the Serial Monitor at 115200 baud with the line ending set to **Newline**, and type two numbers such as `7 -3`.

It needs no extra libraries.

## Commands

| Send | What happens |
|---|---|
| `7 -3` | Multiply in 8 bits |
| `7 -3 5` | Multiply in 5 bits |

## How it works

The algorithm looks at the last bit of Q and the bit that was shifted out before it. `10` means a run of ones begins, so it subtracts M. `01` means the run has ended, so it adds M. Then A, Q and Q₋₁ shift right together. A has one extra guard bit here: without it, the most negative number overflows.

## Tested

The sketch compiles for the **NodeMCU 1.0** (esp8266:esp8266 3.1.2), and GitHub compiles it again on every push. The multiplication lives in `booth.h` without any Arduino code. `tests/test_booth.cpp` checks every pair of numbers for widths up to 8 bits, plus the 16-bit corners: 87,401 products. The code was rewritten in December 2026 and has not run on a real board since.

```bash
g++ -std=c++17 tests/test_booth.cpp -o test_booth && ./test_booth
```

## Licence

[MIT](LICENSE)
