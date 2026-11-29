#include <iostream>
#include "simpleComputer.h"
#include "instruction.h"
#include <fstream>
#include <sstream>
#include <vector>


using namespace std;

void readFile(string fileName, SimpleComputer& computer) {
        ifstream file("test.txt"); // open a file for reading 
        string myText;

        // commands user to enter a file name until a valid one is given
        while (!file) {
            string filename;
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
                computer.addInstruction(instructions[0], instructions[1]);
            }else if (size == 1) {
                computer.addInstruction(instructions[0], "none");
            }
        }
}


int main() {
    string command = "";
    while (command != "q") {
        SimpleComputer computer;
        cout << "Insert filename";

        string filename;
        getline(cin, filename);
        readFile(filename, computer);
    }
    return 0;
}