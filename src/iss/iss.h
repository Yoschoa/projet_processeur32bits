#ifndef ISS_H
#define ISS_H

// Defining constant values for the instruction set architecture
#define NUM_REGISTERS 32
#define MEMORY_SIZE 1024
#define INSTR_WORD_COMP 5

#include <stdio.h>
#include <stdint.h>

typedef struct{
    uint32_t adress;
    uint32_t data;
} MEMORY_CELL;

typedef struct{
    int opcode ;
    int srcReg1;
    int immFlag;
    int srcReg2;
    int destReg;

} INSTR_WORD;


extern int registers[NUM_REGISTERS]; // Array to represent the 32 registers of the processor
extern int dataMemory[MEMORY_SIZE]; // Array to represent the memory of the processor    
extern MEMORY_CELL instrMemory[MEMORY_SIZE]; // Array to represent the instruction memory of the processor
extern int pc;
extern int running;
extern INSTR_WORD currentInstr;

void initISS();

int fillInstructionMemory(FILE *destFile);
int fillDataMemory(FILE *dataFile);

uint32_t fetch();

void decode(uint32_t instruction);
 
void execute();


#endif
