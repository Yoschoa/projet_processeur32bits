// ==========================================
// TEST 2 : FACTORIAL
// ==========================================
// Calculates 5! (5 * 4 * 3 * 2 * 1)

    ADD R0, 5, R1       ;; R1 = n = 5
    ADD R0, 1, R2       ;; R2 = result = 1

LOOP:
    BRAZ R1, END        ;; If n == 0, we are done, jump to END
    MUL R2, R1, R2      ;; result = result * n
    SUB R1, 1, R1       ;; n = n - 1
    JMP LOOP, R31       ;; Repeat loop

END:
    ;; Move the result to R1 to use SCALL 1
    ADD R2, 0, R1       ;; R1 = result
    SCALL 1             ;; Print Integer (R1)
    STOP