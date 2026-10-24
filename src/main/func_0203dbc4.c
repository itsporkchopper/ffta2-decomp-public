#include "types.h"
#pragma opt_propagation off
typedef struct { u16 a, b; u8 pad[0x40]; } E;

void func_0203dbc4(u8 *g, s32 i, u16 *a, u16 *b)
{
    E *e = (E *)(g + 0x5c);
    u16 v = e[i].a;
    if (v == 0xffff) {
        *a = *(u16 *)(g + 0x148);
        *b = *(u16 *)(g + 0x14a);
        return;
    }
    *a = v;
    *b = ((E *)(g + 0x5c))[i].b;
}
