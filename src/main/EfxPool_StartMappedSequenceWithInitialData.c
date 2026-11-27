#include "types.h"

typedef struct H {
    u32 idx : 6;
    u32 mid : 22;
    u32 f : 4;
} H;

typedef struct N {
    u32 w0;
    u32 w4;
    u8 *w8;
    u32 pad[2];
    u16 h14;
    u8 b16;
    u8 b17;
    struct N *next;
    struct N *prev;
    u32 pad2[2];
} N;

typedef struct {
    N t[16];
    N *first;
    N *last;
    N *free;
} G;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern s8 gEfxPoolSequenceMapSelectors[];
extern s8 gEfxPoolMappedSequenceIds[];
extern void MI_CpuCopy8(void *, void *, u32);
extern void Mem_SetAllocMode(u32);
extern void Mem_ResetAllocMode(void);
extern void Efx_SetNewSpriteTextureXFlipEnabled(u32);
extern s32 Efx_StartInstanceSequence(u8 *, s32);

static inline N *find(u32 w)
{
    N *n;
    H *h = (H *)&w;
    if (h->idx >= 16) {
        n = 0;
    } else {
        n = &gEfxPoolEntryAndLoadStatePrefix.t[h->idx];
        if (n->w0 != w) {
            n = 0;
        }
    }
    return n;
}

u32 EfxPool_StartMappedSequenceWithInitialData(u32 h, s32 idx, u8 c, void *src, u32 len, u32 x)
{
    N *n;
    s32 a;
    s32 b;
    s8 *row;

    if (idx <= 0) {
        return 0;
    }
    if (idx >= 11) {
        return 0;
    }
    n = find(h);
    if (n == 0) {
        return 0;
    }
    if (n->w8 == 0) {
        return 0;
    }
    n->w8[8] = c;
    MI_CpuCopy8(src, n->w8 + 0x10, len);
    n->w8[0x1ef] = len;
    row = gEfxPoolSequenceMapSelectors + (n->h14 - 0x176) * 9;
    a = row[n->w8[0x1f0]];
    if (a == -1) {
        return 0;
    }
    row = gEfxPoolMappedSequenceIds + a * 7;
    b = row[idx];
    if (b == -1) {
        return 0;
    }
    Mem_SetAllocMode(5);
    Efx_SetNewSpriteTextureXFlipEnabled(x);
    if (Efx_StartInstanceSequence(n->w8, b) == 0) {
        Efx_SetNewSpriteTextureXFlipEnabled(0);
        Mem_ResetAllocMode();
        return 0;
    }
    Efx_SetNewSpriteTextureXFlipEnabled(0);
    Mem_ResetAllocMode();
    return 1;
}
