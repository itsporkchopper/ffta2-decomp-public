#include "types.h"

typedef struct {
    u8 f0;
    u8 pad1[3];
    u32 f4[2];
    u8 fc;
    u8 fd;
    u8 fe;
    u8 pad2;
    u32 f10;
    u8 f14;
    u8 pad3[3];
    u32 f18;
} G;

typedef struct { u32 a, b; } P;

extern G *gOamEffectStagingPointerStorage;

void Oam_AppendEffectEntry(P *p)
{
    G *g = gOamEffectStagingPointerStorage;
    u8 i = g->fe;
    P *tab;
    if (i + 1 >= g->fd) {
        return;
    }
    tab = (P *)g->f4[g->fc];
    tab[i] = *p;
    g->fe++;
    gOamEffectStagingPointerStorage->f18 = 1;
}
