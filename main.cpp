#include <iostream>
#include "simpleComputer.h"
#include "instruction.h"
#include <fstream>
#include <sstream>
#include <vector>


using namespace std;

void readFile(string filename, SimpleComputer& computer) {
        ifstream file(filename); // open a file for reading 
        string myText;

        // commands user to enter a file name until a valid one is given
        while (!file) {
            cout << "Insert a valid filename:\n";
            getline(cin, filename);
            file.open(filename);    
        }

        // retrieves each instruction and adds the instruction to the computer
        while (getline(file, myText)) {
            istringstream iss(myText);
            string instruction;
            vector<string> instructions;

            while (iss >> instruction) { // break instruction apart if necessary {"JMP", "num"}
                instructions.push_back(instruction);
            }
            int size = instructions.size();

            if (size == 2) {
                computer.addInstruction(instructions[0], instructions[1], size);
            }else if (size == 1) {
                computer.addInstruction(instructions[0], "none", size);
            }
        }
}

void singleLineMode(SimpleComputer& computer, string& command) {
    string opcode = "";
    while (command == "s" && opcode != "hlt" && computer.getProgramCounter() != computer.getInstructionCount()) {
        opcode = computer.runInstruction();
        computer.printState();

        command = "";

        if (opcode == "hlt" || computer.getProgramCounter() == computer.getInstructionCount()) {
            break;
        }

        while (command != "s" && command != "q") {
            cout << "Press s to continue to the next line\n";
            cout << "Press q to quit\n";
            getline(cin, command);
        }
    }
    cout << "End of program\n";
    cout << endl;
}

void executeAllMode(SimpleComputer& computer, string& command) {
    string opcode = "";
    int i = 0;
    
    while (opcode != "hlt" && computer.getProgramCounter() != computer.getInstructionCount()) {
        opcode = computer.runInstruction();
        i++;
        if (i == 2000) {
            command = "";
            while (command != "q" && command != "c") {
                cout << "Would you like to continue? press c or press q to quit\n";
                getline(cin, command);
            }
            i = 0;
        }

        if (command == "q") {
            break;
        }
    }
    cout << "End State:\n";
    computer.printState();
    computer.printAllSourceCode();
    cout << "End of program\n";
    cout << endl;
}

int main() {
    string command = "";
    while (command != "q") {
        SimpleComputer computer;
        cout << "Insert filename\n";

        string filename;
        getline(cin, filename);
        readFile(filename, computer);
        command = "";
        while (command != "q" && command != "s" && command != "a") {
            cout << "Select mode:\n";
            cout << "q -quit, s -single run mode, a -execute all\n";
            getline(cin, command);
        }
        if (command == "s") {
            singleLineMode(computer, command);
        }else if (command == "a") {
            executeAllMode(computer, command);
        }
    }
    return 0;
}