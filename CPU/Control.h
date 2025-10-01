#ifndef CONTROL_H
#define CONTROL_H

#include <stdint.h>
#include "CPU.h"

//Code: 0b0_000_AA_BB
//Load Register from RAM at Address in Origin Register
//to Register at the Adress in Destination
void LOAD(uint8_t &Origin,
		  uint8_t &Destination){

    Destination = Memory[Origin];
}

//Code: 0b0_001_AA_BB
//Store Register from Address in Origin
//to MemoryAdress stored in Destination-Register
void STORE(uint8_t &Origin,
           uint8_t &Destination){

     Memory[Destination] = Origin;
}

//Code: 0b0_010_BB_DataByte
//Loads a DataByte into RegisterB,
//which lays in the following
//RAM-Register of this instruction
void DATA(uint8_t &NotToUse,
          uint8_t &RegisterB){

    RegisterB = Memory[ProgramCounter + 1];
}


//Code: 0b0_011_xx_
void JMP(uint8_t &NotToUse,
         uint8_t &Destination){

	ProgramCounter = Destination;

	/* Parameter &NotToUse is here, 
	 * because otherwise the fPtrOperations (Function Pointer)
     * would have to be overloaded which would cause
     * more code to be written
	 */
}

//Code: 0b0_100_xx_xx
//Jumps to certain address which is represented
//by the following byte in the Memory
void JMPADDR(uint8_t &NotToUse,
             uint8_t &NotToUse2){

    ProgramCounter = Memory[ProgramCounter + 1];
    --ProgramCounter;

    /* Parameter &NotToUse is here,
     * because otherwise the fPtrOperations (Function Pointer)
     * would have to be overloaded which would cause
     * more code to be written
     */
}

//Code: 0b0_101_xx_xx
//Clears all Flags
void CLR(uint8_t &NotToUse,
         uint8_t &NotToUse2){

    CarryOut = 0;
    RegisterA_isLarger = 0;
    RegisterA_equals_RegisterB = 0;
    Zero = 0;
}

//Code: 0b0_110_xx_xx
//Puts Data from Periphery into
//RegisterB
void IN(uint8_t &NotToUse,
        uint8_t &RegisterB){

    RegisterB = PeripheryBus;
}

//Code: 0b0_111_xx_xx
//Puts Data from Register B
//onto the Periphery bus
void OUT(uint8_t &NotToUse,
         uint8_t &RegisterB){

    PeripheryBus = RegisterB;
}

#endif //!CONTROL_H
