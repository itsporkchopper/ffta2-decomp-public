#include "types.h"

typedef struct {
    u32 w0;
    u8 pad4[0xc8];
    s32 wcc;
    u8 padd0[0x5e4 - 0xd0];
    s32 w5e4;
    u32 w5e8;
    u8 pad5ec[0x605 - 0x5ec - 0];
    u8 b605;
    u8 b606;
    u8 pad607[0x620 - 0x607];
    u32 w620;
} G;

extern G *data_ov011_02143ca0;
extern void *Mem_AllocFromHeap(s32, s32, s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 func_020f1aac(void);
extern s32 func_020f1b68(void);

G *func_ov011_0213f0b8(u32 a) {
    G *g = Mem_AllocFromHeap(5, 0x624, 2, 1);
    MI_CpuFill8(g, 0, 0x624);
    g->wcc = -1;
    g->b605 = 0xff;
    g->b606 = 0xff;
    *(u16 *)((u8 *)g + 0x5f2) = 0xffff;
    *(u16 *)((u8 *)g + 0x5ee) = 1;
    *(u16 *)((u8 *)g + 0x5ec) = 1;
    g->w5e8 = 5;
    g->w0 = a;
    g->w5e4 = -1;
    if (func_020f1aac() + func_020f1b68() == 0) {
        g->w620 |= 0x100;
    }
    data_ov011_02143ca0 = g;
    return g;
}
