#include "types.h"
#pragma opt_propagation off
typedef struct { u8 pad0[6]; u16 vc; u8 pad8[0x200]; u32 ime; } R;
void OSi_WaitVCount0(void)
{
    volatile R *r = (volatile R *)0x04000000;
    u32 old = r->ime;
    r->ime = (u32)r;
lp:
    if (r->vc != 0) goto lp;
    r->ime = old;
}
