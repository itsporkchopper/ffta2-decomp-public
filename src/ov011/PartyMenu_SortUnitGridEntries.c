#pragma opt_lifetimes off
#include "types.h"

typedef struct {
    u32 w0;
    u8 pad4[0x6e - 4];
    u8 b6e;
    u8 b6f;
} P;

typedef struct {
    u8 pad0[4];
    P *p4;
    P *arr[25];
    u8 pad6c_[0x6c - 0x70 + 0x4];
} Dummy;

typedef struct {
    u8 pad0[4];
    P *p4;
    P *arr[1];
    u8 pad0c[0x6c - 0xc];
    P *p6c;
    u8 pad70[0x607 - 0x70];
    s8 cnt;
    u8 pad608;
    u8 b609;
} Self;

extern s32 UnitSort_GetComparator(s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Array_SortRecordsWithWorkspace(void *, void *, s32, s32, s32);
extern void MenuUnitSprite_UpdateWorldPositionFromTile(P *);
extern void MapCursor_SetTilePosition(s32, s32);
extern void PartyMenu_MoveMapViewForLayout(Self *, s32);

void PartyMenu_SortUnitGridEntries(Self *self, s32 idx) {
    u32 buf[24];
    u8 s1[0x64];
    s32 r5;
    P * r7;
    s32 r8;
    s32 r9;
    s32 ip;
    r5 = 0;
    r7 = self->p4;
    MI_CpuFill8(buf, 0, 0x60);
    r8 = 0;
    goto c1;
b1:
    r8++;
    if (r7->w0 != 0) {
        buf[r5] = r7->w0;
        r5++;
    }
    r7++;
c1:
    if (r8 < self->cnt) goto b1;
    Array_SortRecordsWithWorkspace(s1, buf, 4, r5, UnitSort_GetComparator(idx));
    MI_CpuFill8(&self->arr[0], 0, 0x64);
    r9 = 0;
    r8 = r9;
    goto c2;
b2:
    {
        ip = 0;
        r7 = self->p4;
        goto c3;
    b3:
        ip++;
        if (r7->w0 == buf[r8]) {
            self->arr[r9] = r7;
            r9++;
        }
        r7++;
    c3:
        if (ip < self->cnt) goto b3;
    }
    r8++;
c2:
    if (r8 < r5) goto b2;
    r8 = 0;
    goto c4;
b4:
    r7 = self->arr[r8];
    r7->b6e = r8 % 6;
    r7->b6f = (r8 / 6) * 2 + 2;
    MenuUnitSprite_UpdateWorldPositionFromTile(r7);
    if (self->p6c == r7) {
        self->b609 = r8;
    }
    r8++;
c4:
    if (r8 < r9) goto b4;
    MapCursor_SetTilePosition(self->p6c->b6e, self->p6c->b6f);
    PartyMenu_MoveMapViewForLayout(self, 3);
}
