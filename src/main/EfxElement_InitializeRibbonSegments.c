#include "types.h"
#pragma opt_lifetimes off
#pragma opt_strength_reduction off
extern s32 EfxElement_InitializeCommonState();
extern void EfxElement_UpdatePositionHistoryAndChannels(void *);
extern s32 Rand_NextBelow(u32);
typedef struct {
    u8 p0[0x10];
    u8 *g;
    u8 p14[0x218 - 0x14];
    struct { s32 x, y; } e[2];
    u8 p228[0x228 - 0x228];
    s16 A[0x80];
    s16 B[0x80];
    s16 C[0x20];
    s16 D[0x20];
} T;
typedef struct { u8 p[0xac]; u32 f_ac; u32 f_b0; } G;
u32 EfxElement_InitializeRibbonSegments(T *a)
{
    u8 *g;
    s32 i;
    if (EfxElement_InitializeCommonState() == 0) return 0;
    g = a->g;
    EfxElement_UpdatePositionHistoryAndChannels(a);
    i = 1;
    goto c1;
b1: a->A[i] = a->A[0];
    a->B[i] = a->B[0];
    i++;
c1: if (i < 0x80) goto b1;
    i = 1;
    goto c2;
b2: a->C[i] = a->C[0];
    a->D[i] = a->D[0];
    i++;
c2: if (i < g[0x2b8]) goto b2;
    i = 0;
    goto c3;
b3: {
        G *e = (G *)(g + 0x108 + i * 0xd8);
        if (e->f_ac == 0) a->e[i].x = 0;
        else a->e[i].x = Rand_NextBelow(e->f_ac);
        if (e->f_b0 == 0) a->e[i].y = 0;
        else a->e[i].y = Rand_NextBelow(e->f_b0);
    }
    i++;
c3: if (i < 2) goto b3;
    return 1;
}
