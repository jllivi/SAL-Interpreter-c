#pragma once
#include <string>
#include "simpleComputer.h"
#include <stdexcept>
using namespace std;


class Instruction {
    public:
        string opcode;
        int data;
        SimpleComputer& computer;

        Instruction(SimpleComputer& simpleComputer, string opcode, int data) : computer(simpleComputer) { // initialize computer
            this->opcode = opcode;
            this->data = data;
        } 

        virtual void execute() = 0; // pure virtual function
        virtual ~Instruction() {}
};

// creates a symbol, adds the symbol name (key) to the symbol table and saves its index (value) that its value will be stored in memory
class DEC : public Instruction {
    public:
        string symbol;
        DEC(SimpleComputer& simpleComputer, string opcode, int data, string symbol) : Instruction(simpleComputer, opcode, data) {
            this->symbol = symbol;
        }

        void execute() override {
            if (computer.getInstructionCount() > computer.getNextSymbolAddr()) {
                throw runtime_error("Memory capacity has been exceeded");
            }
            int availableIndex = computer.getNextSymbolAddr();
            computer.addToSymbolTable(symbol, availableIndex);
            computer.decrementNextSymbolAddr();
        }
};

// loads the value at the memory address of the given symbol into the accumulator
class LDA : public Instruction {
    string symbol;
    public:
    LDA(SimpleComputer& simpleComputer, string opcode, int data, string symbol) : Instruction(simpleComputer, opcode, data) {
        this->symbol = symbol;
    }

    void execute() override {
        int indexOfSymbol = computer.getSymbolIndex(symbol);
        int val = computer.getSymbolData(indexOfSymbol);
        computer.setAccumulator(val);
    }

};

// update accumulator value to given number
class LDI : public Instruction{
    public:
        LDI(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}
        
        void execute() override {
            computer.setAccumulator(data);
        }
};

// stores the content of the accumulator into memory at the address of the corresponding symbol
class STR : public Instruction {
    public:
        string symbol;
        STR(SimpleComputer& simpleComputer, string opcode, int data, string symbol) : Instruction(simpleComputer, opcode, data) {
            this->symbol = symbol;
        }

        void execute() override {
           int indexOfSymbol = computer.getSymbolIndex(symbol);
           computer.setSymbolDataToAccum(indexOfSymbol);
        }
};

// swap accumulator value with data register
class XCH : public Instruction{
    public:
        XCH(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data){}
        
        void execute() override {
           int newDataRegister = computer.getAccumulator();
           computer.setAccumulator(computer.getDataRegister());
           computer.setDataRegister(newDataRegister);
        }
};

// jumps to the memory address of the given number
class JMP : public Instruction {
    public:
        JMP(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}

        void execute() override {
            if (data < 0 || data >= computer.getInstructionCount()) {
                throw out_of_range("JMP is invalid");
            }
            computer.updateProgramCounter(data);
        }
};

// jumps to the memory address of the given number only if the zero flag is set to 1
class JZS : public Instruction {
    public: 
        JZS(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}

        void execute() override {
            if (data < 0 || data >= computer.getInstructionCount()) {
                throw out_of_range("JZS jump is invalid");
            }

            if (computer.getZeroFlag()) {
                computer.updateProgramCounter(data);
            }
        }
};

// jumps to the memory address of the given number only if the overflow flag is set to 1
class JVS : public Instruction {
    public:
        JVS(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}
            
        void execute() override {
            if (data < 0 || data >= computer.getInstructionCount()) {
                throw out_of_range("JVS jump is invalid");
            }

            if (computer.getOverflowFlag()) {
                computer.updateProgramCounter(data);
            }
        }
};

// adds the accumulator and data register and stores the sum in the accumulator,
// the overflow bit is set off when the sum causes an overflow (no modification to the accumulator)
// the zero bit is set off when the sum is 0

class ADD : public Instruction {
    public:
        ADD(SimpleComputer& simpleComputer, string opcode, int data) : Instruction (simpleComputer, opcode, data) {}

        void execute() override {
            long long accumulator = computer.getAccumulator();
            long long dataRegister = computer.getDataRegister();
            long long sum = accumulator + dataRegister;

            if (sum < computer.MIN_INT || sum > computer.MAX_INT) {
                computer.setOverflowFlag(1);
                computer.setZeroFlag(0);    
            }else if (sum == 0) {
                computer.setAccumulator(sum);
                computer.setOverflowFlag(0);
                computer.setZeroFlag(1);
            }else {
                computer.setAccumulator(sum);
                computer.setZeroFlag(0);
                computer.setOverflowFlag(0);
            }
        }
};

// subtracts the accumulator and data register and stores the sum in the accumulator
// the overflow bit is set off when the sum causes an overflow (no modification to the accumulator)
// the zero bit is set off when the sum is 0

class SUB : public Instruction {
    public:
        SUB(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}

        void execute() override {
            long long accumulator = computer.getAccumulator();
            long long dataRegister = computer.getDataRegister();
            long long sum = accumulator - dataRegister;
            if (sum < computer.MIN_INT || sum > computer.MAX_INT) {
                computer.setOverflowFlag(1);
                computer.setZeroFlag(0);
            }else if (sum == 0) {
                computer.setAccumulator(sum);
                computer.setOverflowFlag(0);
                computer.setZeroFlag(1);
            }else {
                computer.setAccumulator(sum);
                computer.setOverflowFlag(0);
                computer.setZeroFlag(0);
            }
        }
};

class HLT : public Instruction {
    public: 
        HLT(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}

        void execute() override {

        }
};
