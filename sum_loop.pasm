; Example 2: sum 1 through 5
LI R1, 1
LI R2, 0
LI R3, 5

loop:
ADD R2, R2, R1
ADDI R1, R1, 1
ADDI R3, R3, -1
BNEZ R3, loop

OUT R2, 0
HALT
