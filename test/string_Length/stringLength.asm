// ==========================================
// TEST 4 : STRING LENGTH (STRLEN)
// ==========================================

    ADD R0, 0, R1       ;; R1 = 0 (Pointer to start of string)
    ADD R0, 0, R2       ;; R2 = 0 (Character count / length)

    ;; 1. First, let's print the string to test SCALL 4!
    SCALL 4             ;; Print String starting at address in R1

LOOP:
    LOAD R1, 0, R3      ;; R3 = mem[pointer]
    BRAZ R3, END        ;; If character is 0 (\0), end the loop

    ADD R2, 1, R2       ;; count = count + 1
    ADD R1, 1, R1       ;; pointer = pointer + 1
    JMP LOOP, R31       ;; Repeat loop

END:
    ;; 2. Now print the length we calculated (Expected: 5)
    ADD R2, 0, R1       ;; Move length to R1 for SCALL
    SCALL 1             ;; Print Integer
    STOP