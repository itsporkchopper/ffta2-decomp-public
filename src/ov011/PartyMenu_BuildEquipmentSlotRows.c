#include "types.h"

typedef struct O O;
struct O {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    O *p7c;
};

typedef struct {
    u8 pad0[0x66];
    u16 h66;
} P6c;

typedef struct {
    u8 pad0[0x6c];
    P6c *p6c;
    u8 pad70[0x5ec - 0x70];
    u16 hec;
} Q;

typedef struct {
    u8 pad0[0x80];
    u8 lo : 8;
    u8 pad81[3];
    u32 f84 : 1;
    u32 pad84 : 31;
    void *p88;
    u16 h8c;
    u16 h8e;
    u32 f90 : 1;
    u32 pad90 : 31;
} E;

typedef struct {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x84 - 0x80];
    Q *q;
    u8 pad88[0x218 - 0x88];
    E *e218;
    s32 pad21c : 11;
    s32 f11 : 1;
} Self;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern u16 *Unit_GetProperty(void *, s32);
extern void *Msg_GetString(s32, s32, s32);
extern u32 ItemIcon_CopyTextureAndGetPaletteIndex(void *, u16);
extern void UiElements_ClearTextUploadMarks(void *);
extern void PartyMenu_SizeListWindowToRows(Self *, s32, s32, s32);

#pragma opt_lifetimes off
s32 PartyMenu_BuildEquipmentSlotRows(Self *self) {
    E *e;
    u16 *tbl;
    s32 i;
    s32 cnt;
    s32 id;
    tbl = Unit_GetProperty(PartyMenu_GetSelectedEntry(self), 0x25);
    e = self->e218;
    if (self->q->hec == 0x14 || self->q->hec == 3) {
        cnt = 6;
    } else {
        cnt = 5;
    }
    i = 0;
    id = 0x23c6;
    goto cond;
body:
    if (i == 5) {
        e->h8c = 0;
        if (self->q->hec == 3) {
            e->p88 = Msg_GetString(id + 0xf, 0, 0);
            e->h8e = 0x1c;
        } else {
            e->p88 = Msg_GetString(id, 0, 0);
            e->h8e = 0x1c;
        }
    } else {
        e->h8c = tbl[i];
        e->p88 = Msg_GetString((u16)(e->h8c + 0x2af8), 0, 0);
        e->h8e = i + 0x17;
        e->lo = ItemIcon_CopyTextureAndGetPaletteIndex(e, e->h8c);
        e->f84 = 1;
    }
    i++;
    e++;
cond:
    if (i < 6) goto body;
    if (self->q->hec == 0x14) {
        e = self->e218 + 5;
        e->f90 = 1;
    }
    i = 0;
    goto cond2;
body2:
    if (self->q->p6c->h66 & (1 << i)) {
        e->f90 = 0;
    }
    i++;
cond2:
    if (i < 5) goto body2;
    if (self->o != 0 && self->o->p7c != 0) {
        UiElements_ClearTextUploadMarks(self->o->p7c->x24);
    }
    if (!self->f11) {
        PartyMenu_SizeListWindowToRows(self, cnt, 5, 0);
    }
    return 0;
}
