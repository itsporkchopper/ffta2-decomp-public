#include "types.h"


typedef union {
    u32 bits;
    float value;
} MslFloatBits;

MslFloatBits gMslFloatNaN = { 0x7fffffff };
