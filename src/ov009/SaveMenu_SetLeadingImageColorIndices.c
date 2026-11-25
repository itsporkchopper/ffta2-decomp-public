#include "types.h"

typedef struct {
    u32 padw[2];
    u32 pad0 : 19;
    u32 f : 3;
} Ent;

typedef struct {
    u32 pad0;
    Ent **tbl;
} Tb;

typedef struct {
    u8 *p0;
    Tb *p4;
    u8 pad8[0x1e - 8];
    u16 h1e;
} A;

extern void UiImage_SetColorIndices(Ent *e, u32 a, u32 b, u32 c);

void SaveMenu_SetLeadingImageColorIndices(A *a)
{
    Tb *t;
    s32 i;
    s32 base;

    base = a->p0[4] + 1;
    t = a->p4;

    i = base;
    goto cond;
body:
    {
        Ent *e = t->tbl[i];
        if (e->f == 2) {
            if (i == base) {
                UiImage_SetColorIndices(e, 0x33, 0x34, 1);
            } else if (i == base + 1) {
                UiImage_SetColorIndices(e, 0x34, 0x35, 1);
            }
        }
    }
    i++;
cond:
    if (i < base + a->h1e) goto body;
}
