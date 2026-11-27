#include "types.h"

typedef struct D { u8 kind; u8 p1; u8 p2; u8 f0 : 1; } D;
typedef struct Q { u8 col; u8 row; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; } Q;
typedef struct E { u16 id; u8 m; u8 lo : 4; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; } E;

extern D *SystemData_GetMenuEntryDefinition(u32 id);
extern Q *SystemData_GetEntryGridCellRecord(u32 id);
extern u32 MenuWidget_HasNonzeroEntryResultCode(u32 id);
extern u32 MenuWidget_IsEntryFlagSet(u32 id);
extern u32 MenuWidget_HasAlternateEntryGridMessage(u32 id);
extern u32 MenuWidget_GetEntryDisplayVariant(u32 id);
extern u8 data_ov007_02142878[];

void MenuWidget_PopulateEntryGridCell(u8 *p, u32 id)
{
    D *d;
    Q *q;
    E *e;
    u32 r;
    s32 i;
    s32 col, row, idx;
    u8 *b;
    s32 fl[8];

    if (id == 0xffff) {
        return;
    }
    d = SystemData_GetMenuEntryDefinition(id);
    if (d->f0 == 0) {
        return;
    }
    q = SystemData_GetEntryGridCellRecord(id);
    if (q->col == 0xff || q->row == 0xff) {
        return;
    }
    idx = q->col;
    idx += q->row * 20;
    b = p + 0x88;
    *(u16 *)(b + idx * 4) = id;
    e = (E *)(b + idx * 4);
    switch (d->kind) {
    case 1:
    case 2:
        e->b4 = (u8)MenuWidget_HasNonzeroEntryResultCode(e->id);
        if (e->b4) {
            e->b5 = (u8)MenuWidget_IsEntryFlagSet(e->id);
        }
        break;
    case 3:
        e->b5 = (u8)MenuWidget_IsEntryFlagSet(e->id);
        if (e->b5) {
            e->b4 = 1;
        }
        break;
    }
    r = MenuWidget_GetEntryDisplayVariant(e->id);
    if (r == 0) {
        return;
    }
    e->lo = data_ov007_02142878[r];
    e->b6 = (u8)MenuWidget_HasAlternateEntryGridMessage(e->id);
    fl[0] = q->b0;
    fl[1] = q->b1;
    fl[2] = q->b2;
    fl[3] = q->b3;
    fl[4] = q->b4;
    fl[5] = q->b5;
    fl[6] = q->b6;
    fl[7] = q->b7;
    i = 0;
    goto cond;
body:
    if (fl[i] != 0) {
        e->m |= 1 << i;
    }
    i++;
cond:
    if (i < 8) goto body;
}
