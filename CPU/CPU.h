#ifndef CPU_H
#define CPU_H

#include <stdint.h>


static uint8_t PeripheryBus = {0x00};

static uint8_t Memory[256]    = {0x00};
static uint8_t ProgramCounter = 0x00;

static uint8_t TemporaryRegister = 0x00;
static uint8_t Accumulator      = 0x00;

static uint8_t Operation = 0x00;


#include "CPU/ALU.h"
#include "CPU/Control.h"
#include "CPU/OperationMacros.h"


uint8_t GeneralPurposeRegister[4] = {0x00};

uint8_t* RegisterA = &GeneralPurposeRegister[0];
uint8_t* RegisterB = &GeneralPurposeRegister[0];


void (*fPtrOperation)(uint8_t &Operand1, uint8_t &Operand2); 


void fetchOperation(){

	Operation = Memory[ProgramCounter];
}

void decodeOperation(){


    if (ALU_OPERATION){

		//if Bit7 (from right) is set, 
		//then it is an ALU Operation

        if (ALU_ADD){

            fPtrOperation = ADD;
        }
        else if (ALU_SHR){

            fPtrOperation = SHR;
        }
        else if (ALU_SHL){

            fPtrOperation = SHL;
        }
        else if (ALU_NOT){

            fPtrOperation = NOT;
        }
        else if (ALU_AND){

            fPtrOperation = AND;
        }
        else if (ALU_OR){

            fPtrOperation = OR;
        }
        else if (ALU_XOR){

            fPtrOperation = XOR;
        }
        else if (ALU_CMPR){

            fPtrOperation = CMPR;
        }

    } else {
		
		//if Bit7 (from right) is off,
		//then it is a Control Operation
	
        if (CONTROL_LOAD){

            fPtrOperation = LOAD;
		}
        else if (CONTROL_STORE){

            fPtrOperation = STORE;
		}
        else if (CONTROL_DATA){

            fPtrOperation = DATA;
        }
        else if (CONTROL_JMP){

            fPtrOperation = JMP;
        }
        else if (CONTROL_JMPADDR){

            fPtrOperation = JMPADDR;
        }
        else if (CONTROL_JMPADDR_FLAG){

            //JMPS depending upon the flags
            if (CONTROL_JC){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JA){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JE){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JZ){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCA){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCE){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCZ){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JAE){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JAZ){

                fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JEZ){

                 fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCAE){

                    fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCAZ){

                    fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCEZ){

                    fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JAEZ){

                    fPtrOperation = JMPADDR;
            }
            else if (CONTROL_JCAEZ){

                    fPtrOperation = JMPADDR;
            }
        }
        else if (CLEAR_ALL_FLAGS){

            fPtrOperation = CLR;
        }
        else if (DATA_OPERATION){

            if (DATA_IN){

                fPtrOperation = IN;
            }
            else if (ADDRESS_IN){

                fPtrOperation = IN;
            }
            else if (DATA_OUT){

                fPtrOperation = OUT;
            }
            else if (ADDRESS_OUT){

                fPtrOperation = OUT;
            }
        }
	}
}

void fetchFirstOperand(){

    if (REGISTER_A_ZERO_ZERO){

		RegisterA = &GeneralPurposeRegister[0];
	}
    else if (REGISTER_A_ZERO_ONE){

		RegisterA = &GeneralPurposeRegister[1];
	}
    else if (REGISTER_A_ONE_ZERO){
		
		RegisterA = &GeneralPurposeRegister[2];
	}
    else if (REGISTER_A_ONE_ONE){

		RegisterA = &GeneralPurposeRegister[3];
	}
}

void fetchSecondOperand() {

    if (REGISTER_B_ZERO_ZERO) {

		RegisterB = &GeneralPurposeRegister[0];
	}
    else if (REGISTER_B_ZERO_ONE) {

		RegisterB = &GeneralPurposeRegister[1];
	}
    else if (REGISTER_B_ONE_ZERO) {

		RegisterB = &GeneralPurposeRegister[2];
	}
    else if (REGISTER_B_ONE_ONE) {

		RegisterB = &GeneralPurposeRegister[3];
	}
}

void executeOperation(){

	fPtrOperation(*RegisterA, *RegisterB);
}

void incrementProgramCounter(){

	++ProgramCounter;
}

void CPU(){

    for (;;) {

		//John-von-Neumann-Cycle
		fetchOperation();
		decodeOperation();
		fetchFirstOperand();
		fetchSecondOperand();
		executeOperation();
		incrementProgramCounter();
	}
}


#endif // !CPU_H
