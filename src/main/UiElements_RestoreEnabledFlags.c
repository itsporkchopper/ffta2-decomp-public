#include "types.h"

typedef struct {
    u8 pad0[6];
    u8 b6;
} D;

typedef struct {
    D *d;
    u8 pad4[4];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} El;

typedef struct {
    u32 f0;
    El **arr;
    s32 n;
    u8 padc[0x10];
    u32 lo : 4;
    u32 mid : 8;
    u32 hi : 20;
} O;

void UiElements_RestoreEnabledFlags(O *o)
{
    s32 i;
    o->mid = 0;
    i = o->n - 1;
    goto cond;
body:
    {
        El *e = o->arr[i];
        i--;
        e->f = e->d->b6;
    }
cond:
    if (i >= 0) goto body;
}
