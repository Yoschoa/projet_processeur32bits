// ==========================================
// TEST 3 : ARRAY MAXIMUM
// ==========================================

    LOAD R0, 0, R1      ;; R1 = length of array (from mem[0])
    ADD R0, 1, R2       ;; R2 = array base address (starts at mem[1])
    LOAD R2, 0, R3      ;; R3 = max_value = array[0]
    ADD R0, 1, R4       ;; R4 = loop counter (i = 1)

LOOP:
    SEQ R4, R1, R5      ;; R5 = 1 if i == length
    BRANZ R5, END       ;; If i == length, end the loop

    ADD R2, R4, R6      ;; R6 = base address + i
    LOAD R6, 0, R7      ;; R7 = array[i]

    SLT R3, R7, R8      ;; R8 = 1 if max_value < array[i]
    BRAZ R8, SKIP       ;; If max_value >= array[i], skip update
    ADD R7, 0, R3       ;; max_value = array[i]

SKIP:
    ADD R4, 1, R4       ;; i = i + 1
    JMP LOOP, R31       ;; Repeat loop

END:
    ;; Print the maximum value (Expected: 89)
    ADD R3, 0, R1       ;; Move max_value to R1
    SCALL 1             ;; Print Integer
    
    ;; Store the max value at address 10 to test STORE
    STORE R0, 10, R3    
    STOP