#include "types.h"

typedef struct {
    u8 pad[0xf4];
    u8 f4;
} O;

void func_0205e930(O *o, u32 v)
{
    o->f4 &= ~4;
    if (v != 0) {
        o->f4 |= 4;
    }
}
