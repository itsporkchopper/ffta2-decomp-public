#include "types.h"

extern void func_0201f188(u32 a);

typedef struct {
    u8 pad[0xe4];
    u32 e4;
    u8 pad2[0xee - 0xe8];
    u8 ee;
} O;

void func_0205ef2c(O *o)
{
    if (o->e4 != 0) {
        func_0201f188(o->e4);
        o->e4 = 0;
    }
    o->ee = 0;
}
