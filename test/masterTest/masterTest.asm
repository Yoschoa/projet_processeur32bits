// ==========================================
// MASTER STRESS TEST (51 Instructions)
// ==========================================

    ;; PART 1: FIBONACCI SEQUENCE GENERATOR
    ADD R0, 15, R1          ;; R1 = 15 (Base memory address for Fibonacci sequence)
    ADD R0, 10, R2          ;; R2 = 10 (Loop counter for 10 numbers)
    ADD R0, 0, R3           ;; R3 = 0 (Fibonacci n-2)
    ADD R0, 1, R4           ;; R4 = 1 (Fibonacci n-1)
    
    STORE R1, 0, R3         ;; Store Fib(0) at mem[15]
    ADD R1, 1, R1           ;; Move memory pointer +1
    SUB R2, 1, R2           ;; Decrement loop counter
    
    STORE R1, 0, R4         ;; Store Fib(1) at mem[16]
    ADD R1, 1, R1           ;; Move memory pointer +1
    SUB R2, 1, R2           ;; Decrement loop counter

FIB_LOOP:
    ADD R3, R4, R5          ;; R5 = Fib(n-1) + Fib(n-2)
    STORE R1, 0, R5         ;; Store newest Fibonacci number
    ADD R4, 0, R3           ;; Shift window: old(n-1) becomes new(n-2)
    ADD R5, 0, R4           ;; Shift window: new(n) becomes new(n-1)
    ADD R1, 1, R1           ;; Move memory pointer +1
    SUB R2, 1, R2           ;; Decrement loop counter
    BRANZ R2, FIB_LOOP      ;; If counter != 0, loop again!

    ;; PART 2: ARRAY STATISTICS (SUM, MIN, MAX)
    ADD R0, 0, R1           ;; R1 = 0 (Array base pointer)
    LOAD R0, 5, R2          ;; R2 = mem[5] (Load array length, which is 5)
    ADD R0, 0, R3           ;; R3 = 0 (This will be our Sum accumulator)
    LOAD R1, 0, R4          ;; R4 = array[0] (Initialize Min value)
    ADD R4, 0, R5           ;; R5 = array[0] (Initialize Max value)
    ADD R0, 0, R6           ;; R6 = 0 (Array index counter 'i')

STAT_LOOP:
    SEQ R6, R2, R7          ;; R7 = 1 if (i == length), else 0
    BRANZ R7, STAT_END      ;; If i == length, jump out of the loop
    LOAD R1, 0, R8          ;; R8 = array[i]
    ADD R3, R8, R3          ;; Sum = Sum + array[i]

    ;; Check Maximum
    SLT R5, R8, R9          ;; R9 = 1 if (Max < array[i])
    BRAZ R9, SKIP_MAX       ;; If R9 == 0, skip the update
    ADD R8, 0, R5           ;; Max = array[i]
SKIP_MAX:

    ;; Check Minimum
    SLT R8, R4, R9          ;; R9 = 1 if (array[i] < Min)
    BRAZ R9, SKIP_MIN       ;; If R9 == 0, skip the update
    ADD R8, 0, R4           ;; Min = array[i]
SKIP_MIN:

    ADD R1, 1, R1           ;; Increment array pointer
    ADD R6, 1, R6           ;; Increment index 'i'
    JMP STAT_LOOP, R0       ;; Safely jump back, dumping return address into R0!

STAT_END:
    ;; PART 3: AVERAGE & BITWISE CHECKSUMS
    DIV R3, R2, R10         ;; R10 = Sum / Length (Calculates Average)
    
    XOR R3, R4, R11         ;; R11 = Sum XOR Min
    OR R11, R5, R11         ;; R11 = R11 OR Max
    AND R11, 255, R11       ;; Mask R11 to only keep the lower 8 bits (0xFF)
    
    SHL R10, 2, R12         ;; R12 = Average << 2 (Multiplies by 4)
    SHR R12, 1, R12         ;; R12 = R12 >> 1 (Divides by 2)

    ;; PART 4: STORE RESULTS AND SYSTEM CALL
    STORE R0, 6, R3         ;; Store Sum at mem[6]
    STORE R0, 7, R4         ;; Store Min at mem[7]
    STORE R0, 8, R5         ;; Store Max at mem[8]
    STORE R0, 9, R10        ;; Store Average at mem[9]
    STORE R0, 10, R11       ;; Store Bitwise Checksum at mem[10]
    STORE R0, 11, R12       ;; Store Shifted Average at mem[11]

    ADD R10, 0, R1          ;; Move the Average into R1 so SCALL can use it
    SCALL 1                 ;; System Call to Print R1
    STOP                    ;; Halt the ISS gracefully
