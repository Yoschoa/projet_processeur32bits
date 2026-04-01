#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <unistd.h>
#include <time.h>
#include "assembler.h"
#include "iss.h"


void printUsage(){

    printf("\nUsage: ./processor [-a <file.asm> -d <output.bin> | -i <instructions.bin>] [-r <data.bin>]\n");
    printf("Options:\n");
    printf("  -a <file.asm>           Assembly file to assemble\n");
    printf("  -d <output.bin>         Destination binary file (used only with -a)\n");
    printf("  -i <instructions.bin>   Pre-assembled instruction binary file\n");
    printf("  -r <data.bin>           Memory data binary file\n");
    printf("\nRules:\n");
    printf("  - Either -a or -i must be provided\n");
    printf("  - -d can only be used with -a\n");

}

int main(int argc, char *argv[]){

    int opt ;
    char *asmFilePath = NULL;
    char *destFilePath = NULL;
    char *instrFilePath = NULL;
    char *memDataFilePath = NULL;

    while ((opt = getopt(argc, argv, "a:d:i:r:")) != -1){

        printf("option -%c \n", opt);
        switch (opt){

            case 'a':
                asmFilePath = optarg;
                printf("option argument: %s\n", asmFilePath);
                break;
            case 'd':
                destFilePath = optarg;
                printf("option argument: %s\n", destFilePath);
                break;
            case 'i':
                instrFilePath = optarg;
                printf("option argument: %s\n", instrFilePath);
                break;
            case 'r':
                memDataFilePath = optarg;
                printf("option argument: %s\n", memDataFilePath);
                break;
            default:
                printUsage();
                return 0;
        }
    }
    

    if (asmFilePath == NULL && instrFilePath == NULL) {
        fprintf(stderr, "Error: You must provide either an assembly file (-a) or a pre-assembled file (-i).\n");
        printUsage();
        exit(EXIT_FAILURE);
    }

    if (asmFilePath != NULL && destFilePath == NULL) {
        fprintf(stderr, "Error: When assembling a file (-a), you must provide a destination binary file (-d).\n");
        printUsage();
        exit(EXIT_FAILURE);
    }

    if (asmFilePath != NULL && instrFilePath != NULL) {
        fprintf(stderr, "Error: Cannot use both -a and -i simultaneously.\n");
        printUsage();
        exit(EXIT_FAILURE);
    }

    FILE *asmFile_ptr;
    FILE *destFile_ptr;

    if (asmFilePath != NULL){

        asmFile_ptr = fopen(asmFilePath, "r");
        destFile_ptr = fopen(destFilePath, "wb");

        if (asmFile_ptr == NULL){
            fprintf(stderr, "Unable to openFile at: %s\n", asmFilePath);
            exit(EXIT_FAILURE);
        }

        if (destFile_ptr == NULL){
            fprintf(stderr, "Unable to openFile at: %s\n", destFilePath);
            exit(EXIT_FAILURE);
        }
        printf("--------------------------------------------------------------------------------------------------------------\n");
        printf("######################################### Assembler execution begins #########################################\n");

        
        runASM(asmFile_ptr, destFile_ptr);

        printf("--------------------------------------------------------------------------------------------------------------\n");
        printf("######################################### Assembler execution completed ######################################\n");
        printf("--------------------------------------------------------------------------------------------------------------\n");

  
            fclose(asmFile_ptr);
            fclose(destFile_ptr);
    }


    
    // Initialisation of the ISS 
    initISS();
    
    FILE *instrFile;
    FILE *memoryFile;
    
    char *finalInstrPath = (instrFilePath != NULL) ? instrFilePath : destFilePath;
    instrFile  = fopen(finalInstrPath, "rb");
    

    if (instrFile == NULL ){
        fprintf(stderr, "Unable to open instruction file\n");
        exit(EXIT_FAILURE);
    }

    int lenDataMem = 0;

    if (memDataFilePath != NULL) {
        memoryFile = fopen(memDataFilePath, "r"); 
        if (memoryFile == NULL){
            fprintf(stderr, "Unable to open memory file\n");
            exit(EXIT_FAILURE);
        }
        lenDataMem = fillDataMemory(memoryFile);
    } else {
        printf("No data memory file provided. Data memory is pre-initialized to zero.\n");
        lenDataMem = 16; // Default to showing the first 16 memory locations
    }


    // Filling the instruction memory array and the data memory array
    int lenInstrMem = fillInstructionMemory(instrFile);


    if (lenInstrMem == 0){
        fprintf(stderr, "Instruction Memory Empty\n");
        exit(EXIT_FAILURE);
    }


    uint32_t   currentInstr;
    clock_t t;

    printf("--------------------------------------------------------------------------------------------------------------\n");
    printf("############################################# ISS execution Begins ###########################################\n");
    printf("--------------------------------------------------------------------------------------------------------------\n");
    
    t = clock(); // Begin counting the execution time

    while(running){
        printf("______________________________________________________________________________________________________________\n");
        printf("______________________________________________________________________________________________________________\n");
        currentInstr = fetch();
        printf("Fetched instruction at PC = %d: 0x%08X\n", pc - 1, currentInstr);
        decode(currentInstr);
        execute();
        for (int j = 0; j < lenDataMem; j++){
            printf("Data Memory [%d]: Data_hex = 0x%08X, Data_dec = %d\n", j, dataMemory[j], dataMemory[j]);
        }
         if (pc == lenInstrMem)
            running = 0;
    }


        fclose(instrFile);
        fclose(memoryFile);

    
    t = clock() - t;
    double executionTime = ((double)t)/CLOCKS_PER_SEC;

    double clockFrequency = (double)lenInstrMem / executionTime;

 


    printf("______________________________________________________________________________________________________________\n");
    printf("--------------------------------------------------------------------------------------------------------------\n");
    printf("########################################## ISS execution Completed ###########################################\n");
    printf("--------------------------------------------------------------------------------------------------------------\n");
    
    printf("Number of Instructions executed: %d\n", lenInstrMem);
    printf("Execution time: %fs\n", executionTime);
    printf("Clock frequency: %f Hz\n", clockFrequency);

    return 0;
    

    

}