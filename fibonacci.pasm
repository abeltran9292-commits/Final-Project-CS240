; Nontrivial example 2: iterative Fibonacci sequence.
; Input: n on port 2. Output: Fib(n) on port 0.

LI R0, 0
IN R1, 2
LI R2, 0
LI R3, 1

loop:
BEQZ R1, done
ADD R4, R2, R3
ADD R2, R3, R0
ADD R3, R4, R0
ADDI R1, R1, -1
JMP loop

done:
OUT R2, 0
HALT
