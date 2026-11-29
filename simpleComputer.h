#pragma once
#include <map>
#include <string>

using namespace std;
class Instruction;

class SimpleComputer {
    private:
        union MemoryBlock{
            Instruction* instruction; // runtime polymorphism
            int data;
        };

        MemoryBlock memory[1024]{};
        int accumulator; 
        int dataRegister;
        int programCounter; 
        int instructionCount; // keep track of the number of instructions in memory
        int nextSymbolAddr;
        int zeroFlag;
        int overflowFlag;  
        int lastExecutedInstr;  
        map<string, int> symbolTable; // symbol name -> index in memory

    public:
        int const MAX_INT = 2147483647;
        int const MIN_INT = -2147483648;

        ~SimpleComputer();
        void addInstruction(string instruction1, string instruction2, int size);
        string runInstruction();
        void printState();
        void printAllSourceCode();
        SimpleComputer(){
            zeroFlag = 0;
            overflowFlag = 0;
            dataRegister = 0;
            instructionCount = 0;
            nextSymbolAddr = 1023;
            accumulator = 0;
            programCounter = 0;
            lastExecutedInstr = 0;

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
        int getInstructionCount() const {
            return instructionCount;
        }
        int getProgramCounter() const {
            return programCounter;
        }

        int getZeroFlag() const {
            return zeroFlag;
        }

        int getOverflowFlag() const {
            return overflowFlag;
        }

        int getNextSymbolAddr() {
            return nextSymbolAddr;
        }

        int getSymbolIndex (string symbol) {
            return symbolTable[symbol];
        }

        // retrieve a symbol's data 
        int getSymbolData (int index) {
            return memory[index].data;
        }

        void setSymbolDataToAccum(int index) {
            memory[index].data = accumulator;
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
        void updateProgramCounter(int index) {
            programCounter = index;
        }

        void setOverflowFlag(int num) {
            overflowFlag = num;
        }

        void addToSymbolTable(string symbol, int index) {
            symbolTable[symbol] = index;
        }

        void decrementNextSymbolAddr() {
            nextSymbolAddr--;
        }

        void incrementInstructionCount() {
            instructionCount++;
        }
};

