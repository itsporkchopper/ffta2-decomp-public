#include "types.h"
typedef struct { u8 pad[6]; u8 f6; u8 pad2[5]; } E;
typedef struct { u8 *o; s32 i; E buf[3]; } L;
extern u32 func_020b4e18(u8 *o, u32 m);
extern s32 func_020efde8(u8 *o, u32 h, u32 k, E *buf);
extern BOOL func_020bbf0c(E *e, u32 add, s32 flag);
static inline BOOL z(u8 *o) {
    return func_020b4e18(o, 6) == 0;
}
#pragma opt_strength_reduction off
u32 func_020bbf5c(u8 *o, s32 a, s32 b) {
    L l;
    s32 j;
    s32 n;
    u32 h;
    u32 r;
    u8 *bp;
    E *be;
    l.o = o;
    r = 0;
    if (z(o) || a < 0) return 0;
    l.i = 0;
    be = l.buf;
    bp = &l.buf[0].f6;
    goto ci;
bi:
    h = ((u16 *)(l.o + 0x44))[l.i];
    if (h == 0) goto ni;
    n = func_020efde8(l.o, h, 3, be);
    j = 0;
    goto cj;
bj:
    if (*(u8 *)(bp + j * 12) != 0) {
        r |= func_020bbf0c((E *)((u8 *)be + j * 12), a, b);
        if (r != 0 && b != 0) return r;
    }
    j++;
cj:
    if (j < n) goto bj;
ni:
    l.i++;
ci:
    if (l.i < 5) goto bi;
    if (r != 0 && b == 0) *(u16 *)(l.o + 0xa) |= 0x2000;
    return r;
}
