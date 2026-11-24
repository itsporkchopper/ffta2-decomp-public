#include "types.h"

typedef struct {
    u8 pad0[0xc];
    u16 h0c;
} D;

typedef struct {
    D *d;
    u8 pad4[4];
    u32 lo : 22;
    u32 f : 1;
    u32 pad : 6;
    u32 h : 1;
    u8 padc[4];
    u16 h10;
} O;

void UiImage_SetWidthPercent(O *o, u32 n)
{
    u32 t = o->d->h0c;
    u16 v;
    t = t * n;
    v = t / 100;
    o->h10 = v;
    o->f = (v != 0);
    o->h = 1;
}
