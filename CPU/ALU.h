#ifndef ALU_H
#define ALU_H

#include <stdint.h>


static uint8_t CarryIn = 0x00;
static uint8_t CarryOut = 0x00;

static uint8_t RegisterA_isLarger = 0x00;
static uint8_t RegisterA_equals_RegisterB = 0x00;

static uint8_t Zero = 0x00;


void CheckIfRegisterB_equalsZero(uint8_t &RegisterB){

    if (RegisterB == 0b00000000){
        Zero = 1;
    }
}

//Code: 0b1000AABB
void ADD(uint8_t &RegisterA,
		 uint8_t &RegisterB){

    RegisterB = RegisterA + RegisterB;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1001AABB
void SHR(uint8_t &RegisterA,
		 uint8_t &RegisterB) {

    RegisterB = RegisterA >> 1;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1010AABB
void SHL(uint8_t &RegisterA,
         uint8_t &RegisterB) {

    RegisterB = RegisterA << 1;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1011AABB
void NOT(uint8_t &RegisterA,
         uint8_t &RegisterB){

    RegisterB = !RegisterA;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1100AABB
void AND(uint8_t &RegisterA,
		 uint8_t &RegisterB) {

	RegisterB = RegisterA & RegisterB;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1101AABB
void OR(uint8_t &RegisterA,
        uint8_t &RegisterB) {

    RegisterB = RegisterA | RegisterB;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1110AABB
void XOR(uint8_t &RegisterA,
         uint8_t &RegisterB) {

    RegisterB = RegisterA ^ RegisterB;

    CheckIfRegisterB_equalsZero(RegisterB);
}

//Code: 0b1111AABB
void CMPR(uint8_t &RegisterA,
          uint8_t &RegisterB){

    RegisterB = RegisterA ^ RegisterB;

    if (RegisterA == RegisterB){
        RegisterA_equals_RegisterB = 1;
    }
    else if (RegisterA > RegisterB){
        RegisterA_isLarger = 1;
    }

    CheckIfRegisterB_equalsZero(RegisterB);
}


#endif // !ALU_H

