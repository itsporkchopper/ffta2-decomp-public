#include "types.h"

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pad9[2];
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} Rec;

typedef struct {
    u8 pad8e[0x8e];
    u16 h8e;
} Ent;

typedef struct {
    u8 pad0[0x1e8];
    void (*cb)(void *);
    u8 pad1ec[0x218 - 0x1ec];
    u8 *tab;
    u32 fl;
} Self;

extern u8 *PartyMenu_GetSelectedEntry(void *);
extern void Unit_ClearEquipmentAbility(u8 *, s32);
extern void PartyMenu_DispatchWindowCallback(void *, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);

void PartyMenu_ApplyAbilityCategoryClear(u8 *a, s32 n) {
    Self *self = (Self *)a;
    Rec *r = *(Rec **)(a + 0x7c);
    s32 idx;
    u8 *ent;
    u8 *o;
    if (r == 0) {
        idx = 0;
    } else {
        idx = r->h9e * (r->ha6 + r->ha4) + (r->ha8 + r->ha2);
    }
    ent = self->tab + idx * 0x94;
    o = PartyMenu_GetSelectedEntry(self);
    switch (*(u16 *)(ent + 0x8e)) {
    case 0x61:
        o[0xf] = 0;
        break;
    case 0x63:
        *(u16 *)(o + 0x4e) = 0;
        break;
    case 0x64:
        Unit_ClearEquipmentAbility(o, 0);
        break;
    }
    self->fl |= 0x800;
    if (self->cb != 0) {
        self->cb(self);
    }
    self->fl &= ~0x800;
    PartyMenu_DispatchWindowCallback(self, n);
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(1);
}
