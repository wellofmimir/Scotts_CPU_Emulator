#include "CPU/CPU.h"

#include <fstream>
#include <string>
#include <iostream>
#include <sstream>
#include <thread>
#include <chrono>

#include <vector>

//#include "Monitor/LEDBar8Bit.h"

void parseBinaryProgramFile(std::string PathToBinaryProgramFile){

    std::ifstream BINARY_FILE(PathToBinaryProgramFile);
    std::string LineOfBinaryCode;

    int BinaryCommandOrData = 0;
    int i = 0;

    while (getline(BINARY_FILE, LineOfBinaryCode)){

        BinaryCommandOrData = std::stoi(LineOfBinaryCode, 0, 2);
        Memory[i++] = BinaryCommandOrData;
    }
}

int main() {

    //parseBinaryProgramFile("/binary");

    //a tiny addition programm
    Memory[0] = 0b01000000;
    Memory[1] = 0b00000001;
    Memory[2] = 0b00100001;
    Memory[3] = 0b00000001;
    Memory[4] = 0b10000001;

    CPU();
    return 0;
}
