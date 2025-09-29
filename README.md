# CS 3503 – Assignment 2: Data Representation & Mapping

## Build
```bash
gcc -std=c11 -O2 -Wall -Wextra -o convert main.c convert.c
```

## Run
Put the test file in the project root as `A2_tests.txt` (or `a2_tests.txt` / `a2_test.txt`) and run:
```bash
./convert A2_tests.txt > output.txt
```
The program prints each case and a final summary like:
```
Test 1: oct_to_bin("725") -> Expected: "111010101", Got: "111010101" [PASS]
...
Summary: 60/60 tests passed
```

## Files
- `convert.c` – implementations for `oct_to_bin`, `oct_to_hex`, `hex_to_bin`,
  `to_sign_magnitude`, `to_ones_complement`, `to_twos_complement`.
- `main.c` – test driver that parses the provided TXT tests and writes results.
- `A2_tests.txt` – provided test cases (place in project root).
- `output.txt` – capture of a test run (redirect program output).

## Notes
- Direct mappings and signed-representation behavior follow the A2 spec.
- Test cases come directly from the provided `A2_tests.txt`.
