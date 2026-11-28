// created to avoid compiler issues such as not knowing what instruction is to be deleted 

#include "simpleComputer.h"
#include "instruction.h"

SimpleComputer::~SimpleComputer() {
    for (int i = 0; i < instructionCount; i++) {                
        delete memory[i].instruction;
    }
}