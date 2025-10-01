#ifndef OPERATION_MACROS_H
#define OPERATION_MACROS_H

#include <stdint.h>
#include <map>
#include <string>
#include "CPU/ALU.h"
#include "CPU/Control.h"


//ALU-OPERATION MAKROS
#define ALU_OPERATION (Operation & (1 << 7))    //if bit7 (seen from right) is set, then it's an ALU Operation
#define ALU_ADD  (!(Operation & (1 << 6)) && !(Operation & (1 << 5)) && !(Operation & (1 << 4)))
#define ALU_SHR  (!(Operation & (1 << 6)) && !(Operation & (1 << 5)) && (Operation & (1 << 4)))
#define ALU_SHL  (!(Operation & (1 << 6)) && (Operation & (1 << 5))  && !(Operation & (1 << 4)))
#define ALU_NOT  (!(Operation & (1 << 6)) && (Operation & (1 << 5))  && (Operation & (1 << 4)))
#define ALU_AND  ((Operation & (1 << 6))  && !(Operation & (1 << 5)) && !(Operation & (1 << 4)))
#define ALU_OR   ((Operation & (1 << 6))  && !(Operation & (1 << 5)) && (Operation & (1 << 4)))
#define ALU_XOR  ((Operation & (1 << 6))  && (Operation & (1 << 5))  && !(Operation & (1 << 4)))
#define ALU_CMPR ((Operation & (1 << 6))  && (Operation & (1 << 5))  && (Operation & (1 << 4)))


//CONTROL OPERATION MAKROS
#define CONTROL_LOAD    (!(Operation & (1 << 6)) && !(Operation & (1 << 5)) && !(Operation & (1 << 4)))
#define CONTROL_STORE   (!(Operation & (1 << 6)) && !(Operation & (1 << 5)) && (Operation & (1 << 4)))
#define CONTROL_DATA    (!(Operation & (1 << 6)) && (Operation & (1 << 5))  && !(Operation & (1 << 4)))
#define CONTROL_JMP     (!(Operation & (1 << 6)) && (Operation & (1 << 5))  && (Operation & (1 << 4)))
#define CONTROL_JMPADDR ((Operation & (1 << 6))  && !(Operation & (1 << 5)) && !(Operation & (1 << 4)))

//CONTROL OPERATIONS FOR JUMPS
#define CONTROL_JMPADDR_FLAG ((Operation & (1 << 6)) && !(Operation & (1 << 5)) && (Operation & (1 << 4)))

#define CONTROL_JC ((Operation & (1 << 3) && CarryOut && !RegisterA_isLarger && !RegisterA_equals_RegisterB && !Zero))
#define CONTROL_JA ((Operation & (1 << 2) && !CarryOut && RegisterA_isLarger && !RegisterA_equals_RegisterB && !Zero))
#define CONTROL_JE ((Operation & (1 << 1) && !CarryOut && !RegisterA_isLarger && RegisterA_equals_RegisterB && !Zero))
#define CONTROL_JZ ((Operation & (1 << 0) && !CarryOut && !RegisterA_isLarger && !RegisterA_equals_RegisterB && Zero))

#define CONTROL_JCA ( (( (Operation & (1 << 3)) && (Operation & (1 << 2))) ) && CarryOut && RegisterA_isLarger && !RegisterA_equals_RegisterB && !Zero)
#define CONTROL_JCE ( (( (Operation & (1 << 3)) && (Operation & (1 << 1))) ) && CarryOut && !RegisterA_isLarger && RegisterA_equals_RegisterB && !Zero)
#define CONTROL_JCZ ( (( (Operation & (1 << 3)) && (Operation & (1 << 0))) ) && CarryOut && !RegisterA_isLarger && !RegisterA_equals_RegisterB && Zero)
#define CONTROL_JAE ( (( (Operation & (1 << 2)) && (Operation & (1 << 1))) ) && !CarryOut && RegisterA_isLarger && RegisterA_equals_RegisterB && !Zero)
#define CONTROL_JAZ ( (( (Operation & (1 << 2)) && (Operation & (1 << 0))) ) && !CarryOut && RegisterA_isLarger && !RegisterA_equals_RegisterB && Zero)
#define CONTROL_JEZ ( (( (Operation & (1 << 1)) && (Operation & (1 << 0))) ) && !CarryOut && !RegisterA_isLarger && RegisterA_equals_RegisterB && Zero)

#define CONTROL_JCAE ( ( (Operation & (1 << 3)) && (Operation & (1 << 2)) && (Operation & (1 << 1))) && CarryOut && RegisterA_isLarger && RegisterA_equals_RegisterB && !Zero)
#define CONTROL_JCAZ ( ( (Operation & (1 << 3)) && (Operation & (1 << 2)) && (Operation & (1 << 0))) && CarryOut && RegisterA_isLarger && !RegisterA_equals_RegisterB && Zero)
#define CONTROL_JCEZ ( ( (Operation & (1 << 3)) && (Operation & (1 << 1)) && (Operation & (1 << 0))) && CarryOut && !RegisterA_isLarger && RegisterA_equals_RegisterB && Zero)
#define CONTROL_JAEZ ( ( (Operation & (1 << 2)) && (Operation & (1 << 1)) && (Operation & (1 << 0))) && !CarryOut && RegisterA_isLarger && RegisterA_equals_RegisterB && Zero)

#define CONTROL_JCAEZ (((Operation & (1 << 3) && ((Operation & (1 << 2)) && ((Operation & (1 << 1) && (Operation & (1 << 0)))) && CarryOut && RegisterA_isLarger && RegisterA_equals_RegisterB && Zero))))

#define CLEAR_ALL_FLAGS ((Operation & (1 << 6)) && (Operation & (1 << 5)) && !(Operation & (1 << 4)))


//DATA/ADDRESS IN AND OUTPUT OPERATIONS

#define DATA_OPERATION ((Operation & (1 << 6)) && (Operation & (1 << 5)) && (Operation & (1 << 4)))

#define DATA_IN     (!(Operation & (1 << 3)) && !(Operation & (1 << 2)))
#define ADDRESS_IN  (!(Operation & (1 << 3)) && (Operation & (1 << 2)))
#define DATA_OUT    ((Operation & (1 << 3)) && !(Operation & (1 << 2)))
#define ADDRESS_OUT ((Operation & (1 << 3)) && (Operation & (1 << 2)))


//FirstOperand
#define REGISTER_A_ZERO_ZERO (!(Operation & (1 << 3)) && !(Operation & (1 << 2)))
#define REGISTER_A_ZERO_ONE  (!(Operation & (1 << 3)) && (Operation & (1 << 2)))
#define REGISTER_A_ONE_ZERO  ((Operation & (1 << 3)) && !(Operation & (1 << 2)))
#define REGISTER_A_ONE_ONE   ((Operation & (1 << 3)) && (Operation & (1 << 2)))

//SecondOperand
#define REGISTER_B_ZERO_ZERO (!(Operation & (1 << 1)) && !(Operation & (1 << 0)))
#define REGISTER_B_ZERO_ONE  (!(Operation & (1 << 1)) && (Operation & (1 << 0)))
#define REGISTER_B_ONE_ZERO  ((Operation & (1 << 1)) && !(Operation & (1 << 0)))
#define REGISTER_B_ONE_ONE   ((Operation & (1 << 1)) && (Operation & (1 << 0)))


#endif // OPERATION_MACROS_H
