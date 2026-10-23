#include "types.h"

typedef struct O { u8 pad[0xb8]; u8 f0 : 1; u8 f1 : 1; u8 f2 : 1; } O;

void func_020e72d0(O *o)
{
    o->f2 = 1;
}
