#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_propagation off
#include "types.h"

typedef struct {
    u32 w0;
    u8 pad4[0x6e - 4];
    u8 b6e;
    u8 b6f;
    u8 pad70[0x70 - 0x70];
} P;

typedef struct {
    u8 pad0[4];
    P *p4;
    P *arr[25];
    P *p6c;
    u8 pad70[0x607 - 0x70];
    s8 cnt;
    u8 pad608;
    u8 b609;
} Self;

extern void MI_CpuFill8(void *, s32, s32);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(P *);
extern void MapCursor_SetMode(s32);
extern void MapCursor_SetTilePosition(s32, s32);

void PartyMenu_RepackUnitGridEntries(Self *self) {
    u32 buf[24];
    P *p;
    s32 j;
    s32 r4;
    s32 r5;
    s32 r6;
    u8 row;
    u8 col;
    u32 w;
    r6 = 0;
    MI_CpuFill8(buf, 0, 0x60);
    r4 = 0;
    goto c1;
b1:
    {
        row = r4 % 6;
        col = (r4 / 6) * 2 + 2;
        j = 0;
        goto c2;
    b2:
        p = &self->p4[j];
        w = p->w0;
        if (w != 0) {
            if (p->b6e == row && p->b6f == col) {
                buf[r6] = w;
                r6++;
                goto d2;
            }
        }
        j++;
    c2:
        if (j < ((volatile Self *)self)->cnt) goto b2;
    d2:;
    }
    r4++;
c1:
    if (r4 < 24) goto b1;
    MI_CpuFill8(&self->arr[0], 0, 0x64);
    r5 = 0;
    r4 = r5;
    goto c3;
b3:
    j = 0;
    p = self->p4;
    goto c4;
b4:
    w = p->w0;
    j++;
    if (w == buf[r4]) {
        self->arr[r5] = p;
        r5++;
    }
    p++;
c4:
    if (j < self->cnt) goto b4;
    r4++;
c3:
    if (r4 < r6) goto b3;
    r4 = 0;
    goto c5;
b5:
    p = self->arr[r4];
    p->b6e = r4 % 6;
    p->b6f = (r4 / 6) * 2 + 2;
    MenuUnitSprite_UpdateWorldPositionFromTile(p);
    if (self->p6c == p) {
        self->b609 = r4;
    }
    r4++;
c5:
    if (r4 < r5) goto b5;
    MapCursor_SetMode(4);
    MapCursor_SetTilePosition(self->p6c->b6e, self->p6c->b6f);
}
