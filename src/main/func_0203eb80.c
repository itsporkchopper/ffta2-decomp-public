#include "types.h"

extern s32 func_0203e49c(void *p);

typedef struct {
    u8 b[0x44];
} E;

#pragma opt_strength_reduction off
u32 func_0203eb80(u8 *o)
{
    s32 i = 0;
    u32 r = 1;
    goto c;
b:
    if (func_0203e49c(&((E *)(o + 0x30))[i]) != 0) {
        r = 0;
    }
    i++;
c:
    if (i < *(s16 *)(o + 0x140)) goto b;
    return r;
}
