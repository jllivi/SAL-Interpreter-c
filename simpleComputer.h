#pragma once
#include <map>

using namespace std;
class Instruction;

class SimpleComputer {
    private:
        union MemoryBlock{
            Instruction* instruction; // runtime polymorphism
            int data;
        };
        int const MAX_INT = 2147483647;
        int const MIN_INT = -2147483648;

        MemoryBlock memory[1024]{};
        int accumulator; 
        int dataRegister;
        int programCounter; 
        int instructionCount; // keep track of the number of instructions in memory
        int zeroFlag;
        int overflowFlag;    
        map<string, int> symbolTable;

    public:
        ~SimpleComputer();
        SimpleComputer() {
            zeroFlag = 0;
            overflowFlag = 0;
            dataRegister = 0;
            instructionCount = 0;
            accumulator = 0;
            programCounter = 0;

            for (int i = 0; i < 1024; i++) {
                memory[i].data = 0;
            }
        }
        int getDataRegister() const {
            return dataRegister;
        }
        int getAccumulator() const {
            return accumulator;
        }

        int getZeroFlag() const {
            return zeroFlag;
        }
        int getOverflowFlag() const {
            return overflowFlag;
        }
        void setDataRegister(int num) {
            dataRegister = num;
        }
        void setAccumulator(int num) {
            accumulator = num;
        }
        void setZeroFlag(int num) {
            zeroFlag = num;
        }
        void setOverflowFlag(int num) {
            overflowFlag = num;
        }
};

