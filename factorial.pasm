; Nontrivial example 1: factorial using repeated addition.
; Input: n on port 2. Output: n! on port 0.

LI R0, 0
IN R1, 2
LI R2, 1

outer:
BEQZ R1, done
LI R3, 0
ADD R4, R1, R0
ADD R5, R2, R0

multiply:
BEQZ R4, product_ready
ADD R3, R3, R5
ADDI R4, R4, -1
JMP multiply

product_ready:
ADD R2, R3, R0
ADDI R1, R1, -1
JMP outer

done:
OUT R2, 0
HALT
