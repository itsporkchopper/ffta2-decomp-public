#include "types.h"

typedef struct {
    u8 pad0[6];
    u16 vc;
    u8 pad8[0x200];
    u32 ime;
} R;

void func_02007bd4(void)
{
    volatile R *r = (volatile R *)0x04000000;
    u32 old = r->ime;

    r->ime = (u32)r;
    while (r->vc != 0) {
    }
    r->ime = old;
}
