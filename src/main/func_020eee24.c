#include "types.h"
typedef struct { u8 p[0x270]; struct { u8 p[8]; u32 f8; u8 p2[0x14]; } e[0x20]; u8 p2[0x40]; u32 f6b0; u32 f6b4; } G;
extern void func_02009594(void *, u32, u32);
extern u32 func_020415ec(u32, u32);
#pragma opt_strength_reduction off
void *func_020eee24(G *g)
{
    u32 i = 0;
    u32 r;
    goto cond;
body:
    if (g->e[i].f8 == 0) {
        void *p = &g->e[i];
        func_02009594(p, 0, 0x20);
        return p;
    }
    i++;
cond:
    if (i < 0x20) goto body;
    r = g->f6b4;
    if (r != 0) {
        g->f6b4 = func_020415ec(r, r);
    } else {
        r = g->f6b0;
        g->f6b0 = func_020415ec(r, r);
    }
    func_02009594((void *)r, 0, 0x20);
    return (void *)r;
}
