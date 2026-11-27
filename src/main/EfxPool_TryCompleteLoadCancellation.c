#include "types.h"

typedef struct N {
    u32 w0;
    u32 w4;
    u32 w8;
    u32 w0c;
    u32 pad[2];
    u32 w18;
    u32 w1c;
    u32 pad2[2];
} N;

typedef struct {
    N t[16];
    N *first;
    N *last;
    N *free;
    u32 cnt;
    u8 b290;
} G;

extern G gEfxPoolEntryAndLoadStatePrefix;
extern s32 Efx_PollLoadRequest(u32);
extern void Efx_CancelLoadRequest(u32);

u32 EfxPool_TryCompleteLoadCancellation(N *n)
{
    if (Efx_PollLoadRequest(n->w0c) == 0) {
        return 0;
    }
    Efx_CancelLoadRequest(n->w0c);
    if ((N *)n->w1c != 0) {
        ((N *)n->w1c)->w18 = n->w18;
    } else {
        gEfxPoolEntryAndLoadStatePrefix.first = (N *)n->w18;
    }
    if ((N *)n->w18 != 0) {
        ((N *)n->w18)->w1c = n->w1c;
    } else {
        gEfxPoolEntryAndLoadStatePrefix.last = (N *)n->w1c;
    }
    n->w1c = 0;
    n->w18 = (u32)gEfxPoolEntryAndLoadStatePrefix.free;
    if (gEfxPoolEntryAndLoadStatePrefix.free != 0) {
        gEfxPoolEntryAndLoadStatePrefix.free->w1c = (u32)n;
    }
    n->w0 &= 0xf000003f;
    n->w8 = 0;
    gEfxPoolEntryAndLoadStatePrefix.free = n;
    gEfxPoolEntryAndLoadStatePrefix.b290 = 0;
    return 1;
}
