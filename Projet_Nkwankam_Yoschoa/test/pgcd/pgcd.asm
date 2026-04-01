// ==========================================
// TEST  : PGCD (Euclidean Algorithm)
// ==========================================
// Calculates the PGCD of a=48 and b=18

    ADD R0, 48, R1      ;; R1 = a = 48
    ADD R0, 18, R2      ;; R2 = b = 18

LOOP:
    SEQ R1, R2, R3      ;; R3 = 1 if a == b
    BRANZ R3, END       ;; If a == b, jump to END

    SLT R2, R1, R3      ;; R3 = 1 if b < a (meaning a > b)
    BRAZ R3, ELSE_BLK   ;; If R3 == 0 (meaning a < b), jump to ELSE_BLK

    ;; If a > b
    SUB R1, R2, R1      ;; a = a - b
    JMP LOOP, R31       ;; Jump back to LOOP, discard return address in R31

ELSE_BLK:
    ;; If b > a
    SUB R2, R1, R2      ;; b = b - a
    JMP LOOP, R31       ;; Jump back to LOOP

END:
    ;; The result is in R1. We print it.
    SCALL 1             ;; Print Integer (R1)
    STOP