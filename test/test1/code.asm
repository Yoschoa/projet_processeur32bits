// ==========================================
// TEST 1: ARRAY SUM
// ==========================================
// This program loads 3 numbers from memory, sums them, 
// and stores the result back into memory.

    ADD R0, 0, R1       ;; R1 = 0 (This will be our Sum accumulator)
    ADD R0, 0, R2       ;; R2 = 0 (This will be our Memory Address pointer)
    ADD R0, 3, R3       ;; R3 = 3 (This is our Loop Counter)

LOOP:
    BRAZ R3, END        ;; If Counter (R3) == 0, jump to END
    LOAD R2, 0, R4      ;; Load data from mem[R2 + 0] into R4
    ADD R1, R4, R1      ;; Sum = Sum + Loaded Data (R1 = R1 + R4)
    ADD R2, 1, R2       ;; Move Memory Pointer to next index (R2 = R2 + 1)
    SUB R3, 1, R3       ;; Decrement Loop Counter (R3 = R3 - 1)
    JMP LOOP, R0        ;; Jump back up to LOOP

END:
    STORE R2, 0, R1     ;; Store the final Sum into memory at the current pointer
    STOP                ;; Halt the processor
