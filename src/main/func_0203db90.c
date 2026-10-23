#include "types.h"

typedef struct {
    u8 pad[0x144];
    u32 f144;
    u8 pad2[0x154 - 0x148];
} E;

#pragma opt_strength_reduction off
E *func_0203db90(E *e)
{
    u32 i = 0;
    goto c;
b:
    if ((e[i].f144 & 0x8000) == 0) {
        return &e[i];
    }
    i++;
c:
    if (i < 0x48) goto b;
    return 0;
}
