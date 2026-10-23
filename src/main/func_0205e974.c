#include "types.h"

typedef struct {
    u8 pad[0x5a];
    u8 f5a;
    u8 pad2[0xf4 - 0x5b];
    u8 f4;
} O;

void func_0205e974(O *o, u32 v)
{
    if (!(o->f4 & 4)) {
        o->f5a = v;
    }
}
