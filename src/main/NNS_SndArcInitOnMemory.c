#include "types.h"
typedef struct E { u32 f0; u32 f4; u32 f8; u32 fc; } E;
typedef struct T { u8 pad[8]; u32 n; E e[1]; } T;
typedef struct H {
    u8 p0[0x10]; u32 f10; u8 p14[4]; u32 f18; u8 p1c[4]; u32 f20;
    u8 p24[0x0c]; u32 f30; u8 p34[0x50]; T *f84; u32 f88; u32 f8c; u32 f90;
} H;
extern H *gNnsCurrentSoundArchive;
extern void MIi_CpuCopy32(u32 a, void *b, u32 c);
#pragma opt_strength_reduction off
void NNS_SndArcInitOnMemory(H *h, u32 base)
{
    u32 i, off;
    MIi_CpuCopy32(base, h, 0x30);
    h->f8c = h->f18 == 0 ? 0 : base + h->f18;
    h->f84 = (T *)(h->f20 == 0 ? 0 : base + h->f20);
    h->f88 = h->f10 == 0 ? 0 : base + h->f10;
    h->f90 = 0;
    i = 0;
    if (i < h->f84->n) {
        off = i;
        do {
            E *e = (E *)((u8 *)h->f84 + 0xc + off);
            e->f8 = e->f0 == 0 ? 0 : base + e->f0;
            off += 0x10;
            i++;
        } while (i < h->f84->n);
    }
    h->f30 = 0;
    gNnsCurrentSoundArchive = h;
}
