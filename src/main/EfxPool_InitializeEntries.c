#include "types.h"

typedef struct N {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
    u32 w4;
    u32 pad[4];
    struct N *next;
    struct N *prev;
    u32 pad2[2];
} N;

typedef struct {
    N t[16];
    N *first;
    N *last;
    N *free;
    u32 cnt;
    u8 b290;
    u8 b291;
} G;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern void MI_CpuFill8(void *, u32, u32);
extern void Efx_ReleaseInstancesByType(u32);

#pragma opt_strength_reduction off
void EfxPool_InitializeEntries(void)
{
    s32 i = 0;
    N *e;

    goto cond;
body:
    e = &gEfxPoolEntryAndLoadStatePrefix.t[i];
    MI_CpuFill8(e, 0, 0x28);
    e->f = 1;
    e->idx = i;
    if (i == 0) {
        e->prev = 0;
    } else {
        e->prev = &gEfxPoolEntryAndLoadStatePrefix.t[i - 1];
    }
    if (i == 15) {
        e->next = 0;
    } else {
        e->next = &gEfxPoolEntryAndLoadStatePrefix.t[i + 1];
    }
    i++;
cond:
    if (i < 16) goto body;
    gEfxPoolEntryAndLoadStatePrefix.cnt = 0;
    gEfxPoolEntryAndLoadStatePrefix.b290 = 0;
    gEfxPoolEntryAndLoadStatePrefix.first = 0;
    gEfxPoolEntryAndLoadStatePrefix.last = 0;
    gEfxPoolEntryAndLoadStatePrefix.free = &gEfxPoolEntryAndLoadStatePrefix.t[0];
    Efx_ReleaseInstancesByType(1);
    gEfxPoolEntryAndLoadStatePrefix.b291 = 0;
}
