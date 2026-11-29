// created to avoid compiler issues such as not knowing what instruction is to be deleted 

#include "simpleComputer.h"
#include "instruction.h"

SimpleComputer::~SimpleComputer() {
    for (int i = 0; i < instructionCount; i++) {                
        delete memory[i].instruction;
    }
}

void SimpleComputer::addInstruction(string instruction1, string instruction2) {
    if (instructionCount > nextSymbolAddr) {
       throw runtime_error("Memory cap has been exceeded"); 
    }
    Instruction* instruction;
    if (instruction1 == "DEC") {
        instruction = new DEC(*this, "dec", 0, instruction2);
    }else if (instruction1 == "LDA") {
        instruction = new LDA(*this, "lda", 0, instruction2);
    }else if (instruction1 == "LDI") {
        int num = stoi(instruction2);
        instruction = new LDI(*this, "ldi", num);
    }else if (instruction1 == "STR") {
        instruction = new STR(*this, "str", 0, instruction2);
    }else if (instruction1 == "XCH") {
        instruction = new XCH(*this, "xch", 0);
    }else if (instruction1 == "JMP") {
        int num = stoi(instruction2);
        instruction = new JMP(*this, "jmp", num);
    }else if (instruction1 == "JZS") {
        int num = stoi(instruction2);
        instruction = new JZS(*this, "jzs", num);
    }else if (instruction1 == "JVS") {
        int num = stoi(instruction2);
        instruction = new JVS(*this, "jvs", num);
    }else if (instruction1 == "ADD") {
        instruction = new ADD(*this, "add", 0);
    }else if (instruction1 == "SUB") {
        instruction = new SUB(*this, "sub", 0);
    }else {
        instruction = new HLT(*this, "hlt", 0);
    }

    memory[instructionCount].instruction = instruction;
    instructionCount++;
}

// run the next instruction in memory
string SimpleComputer:: runInstruction() {

    if (programCounter < 0 || programCounter >= instructionCount) {
        throw out_of_range("Program counter is accessing invalid memory");
    }
    Instruction* instruction = memory[programCounter].instruction;
    programCounter++;
    instruction->execute();
    return instruction->opcode;
}