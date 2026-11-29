// created to avoid compiler issues such as not knowing what instruction is to be deleted 

#include "simpleComputer.h"
#include "instruction.h"
#include <iostream>
#include <cctype>

SimpleComputer::~SimpleComputer() {
    for (int i = 0; i < instructionCount; i++) {                
        delete memory[i].instruction;
    }
}

void SimpleComputer::addInstruction(string instruction1, string instruction2, int size) {
    if (instructionCount > nextSymbolAddr) {
       throw runtime_error("Memory cap has been exceeded"); 
    }
    Instruction* instruction;
    
    string opcode = instruction1;
    for (auto& letter : opcode) {
        letter = tolower(letter);
    }

    if (size == 2) {
        opcode += " " + instruction2;
    }

    if (instruction1 == "DEC") {
        instruction = new DEC(*this, opcode, 0, instruction2);
    }else if (instruction1 == "LDA") {
        instruction = new LDA(*this, opcode, 0, instruction2);
    }else if (instruction1 == "LDI") {
        int num = stoi(instruction2);
        instruction = new LDI(*this, opcode, num);
    }else if (instruction1 == "STR") {
        instruction = new STR(*this, opcode, 0, instruction2);
    }else if (instruction1 == "XCH") {
        instruction = new XCH(*this, opcode, 0);
    }else if (instruction1 == "JMP") {
        int num = stoi(instruction2);
        instruction = new JMP(*this, opcode, num);
    }else if (instruction1 == "JZS") {
        int num = stoi(instruction2);
        instruction = new JZS(*this, opcode, num);
    }else if (instruction1 == "JVS") {
        int num = stoi(instruction2);
        instruction = new JVS(*this, opcode, num);
    }else if (instruction1 == "ADD") {
        instruction = new ADD(*this, opcode, 0);
    }else if (instruction1 == "SUB") {
        instruction = new SUB(*this, opcode, 0);
    }else {
        instruction = new HLT(*this, opcode, 0);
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
    lastExecutedInstr = programCounter;
    programCounter++;
    instruction->execute();
    return instruction->opcode;
}

void SimpleComputer:: printState() {
    Instruction* instruction = memory[lastExecutedInstr].instruction;
    /*
    s – Execute a single line of code, starting from the instruction at memory address 0; update the PC, the
    registers and memory according to the instruction; and print the value of the registers, the zero and
    overflow bits, and only the memory locations that store source code or program data after the line is
    executed.
    a – Execute all the instructions until a halt instruction is encountered or there are no more instructions to
    be executed. The program’s source code and data used by the program are printed.
    */

    cout << "Source code: " << instruction->opcode << " Memory Location: " << lastExecutedInstr << endl;
    cout << "Accumulator: " << accumulator << endl;
    cout << "Data register: " << dataRegister << endl;
    cout << "Zero flag: " << zeroFlag << endl;
    cout << "Overflow flag: " << overflowFlag << endl;
    cout << "Program counter: " << programCounter << endl;
    cout << "Symbols: " << endl;
    for (auto map : symbolTable) {
        int val = memory[map.second].data;
        cout << "Symbol: " << map.first << " Value: " << val << endl; 
        cout << "Memory Location: " << map.second << endl;
    }
    cout << endl;
}

void SimpleComputer::printAllSourceCode() {
    cout << "SourceCode:\n";
    for (int i = 0; i < instructionCount; i++) {
        Instruction* instruction = memory[i].instruction;
        cout << "Memory Location: " << i << " " << instruction->opcode << endl;
    }
}