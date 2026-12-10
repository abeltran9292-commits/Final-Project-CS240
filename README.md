# PicoASM Module 2: Working Implementation

PicoASM is implemented as a small assembler and interpreter in C++17. It supports the complete 16-instruction core set from Module 1, labels, comments, memory, branches, arithmetic, logic, and I/O.

## Build

```bash
g++ -std=c++17 -Wall -Wextra -pedantic picoasm.cpp -o picoasm
```

## Run the examples

```bash
./picoasm add.pasm
./picoasm sum_loop.pasm
./picoasm memory_or.pasm
```

Expected outputs:

```text
add.pasm       -> 12
sum_loop.pasm  -> 15
memory_or.pasm -> 255
```

## Run automated tests

```bash
./picoasm --test
```

The test suite contains 12 tests: arithmetic, memory, looping, branching, bitwise operations, character output, NOP, invalid registers, immediate overflow, undefined labels, and invalid memory addresses.

## Implementation decisions

- Labels are resolved in a two-pass assembly process.
- Instructions are encoded as 16-bit words according to the Module 1 specification.
- Memory contains 512 16-bit words.
- Branches use absolute instruction addresses because the original specification defined 9-bit branch addresses.
- Port 0 prints integers, port 1 prints ASCII characters, port 2 reads an integer, and port 3 prints a newline.
- The interpreter stops after 100,000 instructions if a program does not halt, preventing accidental infinite loops during testing.

## Progress report

### Completed

- Implemented all 16 PicoASM instructions.
- Implemented two-pass label resolution.
- Implemented register and immediate validation.
- Implemented memory load and store operations.
- Implemented arithmetic and logical operations.
- Implemented conditional branches and jumps.
- Implemented input and output ports.
- Implemented the three Module 1 example programs.
- Added 12 automated tests, including invalid input tests.
- Verified that the project builds and runs with the documented commands.

### Blocked

- No major blockers remain for the proof-of-concept implementation.

### Remaining work

- Add a separate listing mode that displays machine-code encodings.
- Add more extensive flag testing for carry and signed overflow.
- Add a standalone assembler output file format.
- Add interactive debugging with register and memory inspection.
- Expand the test suite to cover every opcode and boundary value.

## Proof-of-concept demonstration

Running:

```bash
./picoasm --test
```

produces:

```text
PASS addition
PASS subtraction
PASS memory
PASS loop
PASS branch zero
PASS bitwise OR
PASS character output
PASS nop
PASS invalid register
PASS immediate overflow
PASS undefined label
PASS bad memory address
12/12 tests passed.
```

## Sources and collaboration

The implementation is based on the PicoASM language specification from Final Project Module 1 and the course reading for Final Project Module 2. No external code was used.
