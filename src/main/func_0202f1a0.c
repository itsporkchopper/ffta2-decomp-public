#include "types.h"

typedef struct F { u8 pad[0x265]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; } F;
typedef struct O { u8 pad[0xec]; F *fec; } O;
#define W(p, off) (*(s32 *)((u8 *)(p) + (off)))

extern void func_ov000_01ffeb28(u8 *a, u8 *b, u8 *c);

void func_0202f1a0(O *o, u8 *s)
{
    if (s == 0) return;
    if (o->fec->b0) {
        W(o, 0x7c) += W(s, 0x90);
        W(o, 0x80) += W(s, 0x94);
        W(o, 0x84) += W(s, 0x98);
        W(o, 0x8c) += W(s, 0xa0);
        W(o, 0x90) += W(s, 0xa4);
        W(o, 0x94) += W(s, 0xa8);
        W(o, 0x9c) += W(s, 0xb0);
        W(o, 0xa0) += W(s, 0xb4);
        W(o, 0xa4) += W(s, 0xb8);
    }
    if (o->fec->b1) {
        W(o, 0xe0) = (W(o, 0xe0) * W(s, 0x1d8)) >> 12;
        W(o, 0xe4) += W(s, 0x1dc);
        W(o, 0xe8) += W(s, 0x1e0);
    }
    if (o->fec->b2) {
        W(o, 0xac) += W(s, 0xf0);
        W(o, 0xb0) += W(s, 0xf4);
        W(o, 0xb4) += W(s, 0xf8);
        W(o, 0xbc) += W(s, 0xd0);
        W(o, 0xc0) += W(s, 0xd4);
        W(o, 0xc4) += W(s, 0xd8);
    }
    if (o->fec->b3) {
        W(o, 0xcc) = (W(o, 0xcc) * W(s, 0x100)) >> 12;
        W(o, 0xd0) = (W(o, 0xd0) * W(s, 0x104)) >> 12;
        W(o, 0xd4) = (W(o, 0xd4) * W(s, 0x108)) >> 12;
    }
    if (o->fec->b4) func_ov000_01ffeb28((u8 *)o + 0xdc, (u8 *)o + 0xdc, s + 0x1d0);
}
