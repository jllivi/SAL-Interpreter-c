#pragma once
#include <string>
#include "simpleComputer.h"
using namespace std;


class Instruction {
    public:
        string opcode;
        int data;
        SimpleComputer& computer;

        Instruction(SimpleComputer& simpleComputer, string opcode, int data) : computer(simpleComputer) {
            this->opcode = opcode;
            this->data = data;
        } // initialize computer

        virtual void execute() = 0; // pure virtual function
        virtual ~Instruction() {}
};

// update accumulator value to given number
class LDIInstruction : public Instruction{
    public:
        LDIInstruction(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data) {}
        void execute() override {
            computer.setAccumulator(data);
        }
};

// swap accumulator value with data register
class XCHInstruction : public Instruction{
    public:
        XCHInstruction(SimpleComputer& simpleComputer, string opcode, int data) : Instruction(simpleComputer, opcode, data){}
        void execute() override {
           int newDataRegister = computer.getAccumulator();
           computer.setAccumulator(computer.getDataRegister());
           computer.setDataRegister(newDataRegister);
        }
};