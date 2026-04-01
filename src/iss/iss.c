#include <stdio.h>
#include <stdlib.h>
#include "iss.h"
#include "assembler.h"

INSTR_WORD currentInstr = {0, 0, 0, 0, 0}; // Initialize the current instruction word with default values



 int registers[NUM_REGISTERS]; // Array to represent the 32 registers of the processor
 int dataMemory[MEMORY_SIZE]; // Array to represent the memory of the processor    
 MEMORY_CELL instrMemory[MEMORY_SIZE]; // Array to represent the instruction memory of the processor
 int pc;
 int running;

void initISS() {
    // Initialize registers and memory
    for (int i = 0; i < NUM_REGISTERS; i++) {
        registers[i] = 0;
    }
    for (int i = 0; i < MEMORY_SIZE; i++) {
        dataMemory[i] = 0;
        instrMemory[i].adress = 0;
        instrMemory[i].data = 0;
    }
    pc = 0;
    running = 1;
}   

int fillInstructionMemory(FILE *destFile) {
    int i = 0;

    if (destFile == NULL)
        exit(EXIT_FAILURE);
while(fscanf(destFile, "0x%08X 0x%08X\n", &instrMemory[i].adress, &instrMemory[i].data) == 2)   {

    printf("Instruction Memory [%d]: Address = 0x%08X, Data = 0x%08X\n\n", i, instrMemory[i].adress, instrMemory[i].data);
    i++;
}
    return i; // Return the number of instructions loaded into the instruction memory
}

int fillDataMemory(FILE *dataBinFile){
    int i = 0;
    uint32_t addr, data;
      if (dataBinFile == NULL)
        exit(EXIT_FAILURE);
 
    while (fscanf(dataBinFile, "0x%x 0x%x\n", &addr, &data) == 2) {
        dataMemory[addr] = data; // Directly maps the address to the array index!
        printf("Data Memory [%d]: Data = 0x%08X\n\n", i, dataMemory[i]);
        i++;
    }
    return i; // Return the number of instructions loaded into the instruction memory
}


uint32_t fetch() {
    if (pc < MEMORY_SIZE) {
        return instrMemory[pc++].data; // Fetch the instruction at the current PC and increment PC
    } else {
        fprintf(stderr, "PC out of bounds\n");
        exit(EXIT_FAILURE);
    }
}

void decode(uint32_t instruction){

    FORMAT opformat;
    currentInstr.opcode = (instruction >> 27) & 0x1F; // Extract the opcode from the instruction    
    opformat = INSTRUCTIONS[currentInstr.opcode].format[0];
    printf("Decoded Opcode: %d\n", currentInstr.opcode);
    printf("Instruction Format: %d\n", opformat);
    printf("Raw Instruction: 0x%08X\n", instruction);
    switch(opformat)
    {
        case FORMAT_R:
            currentInstr.srcReg1 = (instruction >> 22) & 0x1F;
            currentInstr.immFlag = (instruction >> 21) & 0x1;
            currentInstr.srcReg2 = (instruction >> 5) & 0xFFFF;
            currentInstr.destReg = instruction & 0x1F;
            break;
        case FORMAT_JR:
            currentInstr.srcReg1 = (instruction >> 22) & 0x1F;
            currentInstr.immFlag = (instruction >> 21) & 0x1;
            currentInstr.srcReg2 = (instruction >> 5) & 0xFFFF;
            currentInstr.destReg = instruction & 0x1F;
            break;
        case FORMAT_B:
            currentInstr.srcReg1 = (instruction >> 22) & 0x1F;
            currentInstr.srcReg2 = instruction & 0x3FFFFF;
            break; 
        case FORMAT_S:
            currentInstr.srcReg1 = instruction & 0x7FFFFFF;
            break;
        case FORMAT_H:
            break;
        default:
            break;
    }

}

void execute() {
    // Implement the logic to execute the instruction based on the opcode and operands
    switch (currentInstr.opcode) {
        case 0: // OP: STOP
            running = 0;
            break;
        case 1: // OP ADD
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] + (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 2: // OP SUB
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] - (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 3: // OP MULT
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] * (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 4: // OP DIV
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] / (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 5: // OP AND
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] & (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 6: // OP OR
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] | (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 7: // OP XOR
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] ^ (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 8: // OP SHL
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] << (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            break;
        case 9: // OP SHR
            registers[currentInstr.destReg] = registers[currentInstr.srcReg1] >> (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);    
            break;
        case 10: // OP SLT
            registers[currentInstr.destReg] = (registers[currentInstr.srcReg1] < (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2])) ? 1 : 0;
             break;
        case 11: // OP SLE
            registers[currentInstr.destReg] = (registers[currentInstr.srcReg1] <= (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2])) ? 1 : 0;
            break;
        case 12: // OP SEQ
            registers[currentInstr.destReg] = (registers[currentInstr.srcReg1] == (currentInstr.immFlag ? currentInstr.srcReg2 : registers[currentInstr.srcReg2])) ? 1 : 0;
            break;
        case 13: // OP LOAD
            int ldOffset = (currentInstr.immFlag? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            registers[currentInstr.destReg] = dataMemory[registers[currentInstr.srcReg1] + ldOffset];
            break;
        case 14: // OP STORE
            int stOffset = (currentInstr.immFlag? currentInstr.srcReg2 : registers[currentInstr.srcReg2]);
            dataMemory[registers[currentInstr.srcReg1] + stOffset] = registers[currentInstr.destReg];
            printf("Stored value 0x%08X, (%d) at address 0x%08X\n", registers[currentInstr.destReg], dataMemory[registers[currentInstr.srcReg1] + stOffset], registers[currentInstr.srcReg1] + stOffset);
            break;
        case 15: // OP JUMP
            registers[currentInstr.destReg] = pc;
            pc = (currentInstr.immFlag? currentInstr.srcReg1 : registers[currentInstr.srcReg1]);
            break;
        case 16: // OP BRAZ
            pc = (!registers[currentInstr.srcReg1]? currentInstr.srcReg2 : pc);
            break;
        case 17: // OP BRANZ
            pc = (registers[currentInstr.srcReg1]? currentInstr.srcReg2 : pc);
            break;
        case 18: // OP SCALL

            printf("System Call with code: %d\n", currentInstr.srcReg1);
            
            switch (currentInstr.srcReg1){

                case 0:
                    printf("System Call [%d] -> Waiting user input: \n", currentInstr.srcReg1);
                    scanf("%d", &registers[1]);
                    break;
                case 1:
                     printf("System Call [%d] -> Print \n", currentInstr.srcReg1);
                     printf("R1 = [%d]\n", registers[1]);
                    break;
                case 3:
                    printf("System Call [%d] -> Print Char\n", currentInstr.srcReg1);
                    printf("R1 = [%c]\n", registers[1]);
                    break;
                case 4:
                    printf("System Call [%d] -> Print String\n", currentInstr.srcReg1);
                   printf("R1 = [");
                    
                    int strPtr = registers[1]; 
                    
                    while (strPtr < MEMORY_SIZE && dataMemory[strPtr] != 0) {
                        printf("%c", (char)dataMemory[strPtr]);
                        strPtr++;
                    }
                    
                    printf("]\n");
                    break;
            }

            break;

        default:
            fprintf(stderr, "Unknown opcode: %d\n", currentInstr.opcode);
            exit(EXIT_FAILURE);
    }
    registers[0] = 0; // Ensure R0 is always 0
    for (int i = 0; i < NUM_REGISTERS; i++){
        printf("R[%d]: [%d]\t", i, registers[i]);
        if ((i + 1) % 4 == 0)
            printf("\n");
    }
    printf("\n");
}


/* int main(){
    
    initISS();
    
    FILE *destFile;

    destFile = fopen("./output.bin", "rb");
    
    if (destFile == NULL){
        printf("Error opening the file\n");
        perror("fopen");
    }

    int lengthInstr; 
    uint32_t instr;

    lengthInstr = fillinstructionMemory(destFile);
    
    while (running){

        instr = fetch();
        decode(instr);
        execute(instr);

        if (pc == lengthInstr)
            running = 0;
    }
    

    fclose(destFile);

    return 0;

} */