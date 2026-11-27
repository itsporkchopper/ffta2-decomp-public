#include "types.h"

typedef struct {
    u8 pad0[4];
    u16 h4;
} Ent;

typedef struct {
    u8 pad0[0x4e];
    u16 h4e;
    u16 h50;
} Obj;

typedef struct {
    u8 pad0[0x208];
    s32 w208;
    u8 pad20c[0x218 - 0x20c];
    u8 *tab;
} Self;

typedef struct {
    u32 w0;
    u32 w4;
    s32 w8;
} Arg;

extern Obj *PartyMenu_GetSelectedEntry(Self *);
extern s32 Unit_GetProperty(void *, s32);
extern void Unit_ClearEquipmentAbility(void *, u32);
extern s32 PartyMenu_GetEntryMode(void);
extern void *UiElement_FindById(void *, s32);
extern u32 Msg_GetString(u16, s32, s32);
extern void UiText_SetString(void *, u32, s32);
extern void ItemInfo_RequestRefresh(void);
extern void Sound_PlayMenuHenseiEffect(s32);
extern void PartyMenu_BeginLinkedWindowHide(Self *);

void PartyMenu_ApplyAbilitySlotSelection(Self *self, Arg *arg) {
    Obj *o = PartyMenu_GetSelectedEntry(self);
    Ent *e = (Ent *)(self->tab + 0x84 + arg->w8 * 12);
    u16 v = 0;
    void *p;
    switch (self->w208) {
    case 0x63:
        o->h4e = e->h4;
        v = Unit_GetProperty(o, 0x28);
        break;
    case 0x64:
        Unit_ClearEquipmentAbility(o, e->h4);
        o->h50 = e->h4;
        v = Unit_GetProperty(o, 0x29);
        break;
    }
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6 || PartyMenu_GetEntryMode() == 1 || PartyMenu_GetEntryMode() == 2) {
        p = UiElement_FindById((u8 *)self + 0x24, 0x15);
    } else {
        p = UiElement_FindById((u8 *)self + 0x24, 0x10);
    }
    UiText_SetString(p, Msg_GetString(v + 0xbb8, 0, 0), 0);
    ItemInfo_RequestRefresh();
    Sound_PlayMenuHenseiEffect(0);
    PartyMenu_BeginLinkedWindowHide(self);
}
