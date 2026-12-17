# PicoASM Final Demonstration

PicoASM is a custom 16-bit assembly language with a C++17 assembler and interpreter. This repository is the Route 1 final demonstration for the project.

## Project goal

PicoASM gives users a small assembly language that demonstrates registers, fixed-width instruction encoding, labels, arithmetic, logic, memory, branches, and I/O. The interpreter executes assembled programs and reports their output.

## Build and run

```bash
make
```

Run the original examples:

```bash
./picoasm add.pasm
./picoasm sum_loop.pasm
./picoasm memory_or.pasm
```

Run the two final nontrivial examples:

```bash
printf "5\n" | ./picoasm factorial.pasm
printf "10\n" | ./picoasm fibonacci.pasm
```

Run the automated tests:

```bash
make test
```

## Final examples

### Example 1: Factorial

`factorial.pasm` reads an integer and calculates its factorial using repeated addition because PicoASM does not have a multiply instruction.

```text
Input: 5
Expected output: 120
Actual output: 120
```

The edge case input 0 produces 1.

### Example 2: Fibonacci

`fibonacci.pasm` reads an integer and calculates the corresponding Fibonacci number using an iterative loop.

```text
Input: 10
Expected output: 55
Actual output: 55
```

The edge case input 0 produces 0.

See `demo_results.txt` for all commands and results.

## Implementation

- 16-bit instruction words
- Eight registers, `R0` through `R7`
- 512-word memory
- Two-pass label resolution
- Arithmetic and bitwise instructions
- Load/store instructions
- Absolute jumps and conditional branches
- Integer and character I/O ports
- Runtime instruction limit to stop accidental infinite loops

## Test results

The project includes 12 automated tests covering arithmetic, subtraction, memory, looping, branches, bitwise OR, character output, NOP, invalid registers, immediate overflow, undefined labels, and invalid memory addresses. All 12 tests pass. The two final examples add four input/output checks, including two edge cases.

## Limitations

- The language does not currently implement multiplication, division, or signed comparison instructions.
- Runtime input is expected to be a valid integer.
- The interpreter does not yet provide a visual debugger.
- Branch addresses are absolute rather than PC-relative.

## Sources and collaboration

The design is based on the course reading and the PicoASM specification from Part I. No outside code was used.
