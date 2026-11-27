#include "types.h"

typedef struct {
    u8 pad0[8];
    u32 w8;
} P;

typedef struct {
    u8 pad0[0x8e];
    u16 h8e;
    s32 f90 : 1;
    s32 pad90b : 31;
} E;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    s16 ha0;
    s16 ha2;
    s16 ha4;
    s16 ha6;
    s16 ha8;
} O;

typedef struct {
    u8 pad0[0x7c];
    O *o;
    u8 pad80[0x204 - 0x80];
    s32 w204;
    u8 pad208[0x214 - 0x208];
    s32 w214;
    E *e218;
} Self;

extern void *PartyMenu_GetSelectedEntry(Self *);
extern void PartyMenu_ShowSharedMessagePanelIfNeeded(Self *);
extern void PartyMenu_ShowMessagePanelForView(Self *, s32, s32);
extern s32 PartyMenu_EnsureAndClearWindowStorage(Self *, s32);
extern s32 PartyMenu_BuildAbilityCategoryRows(Self *);
extern s32 PartyMenu_GetEntryMode(void);
extern P *UiElement_FindById(void *, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowAbilityCategory(u16);
extern void ItemInfo_SetAbilityCategory(u16);

s32 PartyMenu_PrepareAbilityCategoryWindow(Self *self) {
    s32 n;
    s32 r;
    s32 t;
    E *e;
    s32 j;
    u16 h;
    PartyMenu_GetSelectedEntry(self);
    PartyMenu_ShowSharedMessagePanelIfNeeded(self);
    PartyMenu_ShowMessagePanelForView(self, 5, 0x23c1);
    PartyMenu_EnsureAndClearWindowStorage(self, 0x2e4);
    n = PartyMenu_BuildAbilityCategoryRows(self);
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        P *p = UiElement_FindById((u8 *)self + 0x24, 0xe);
        p->w8 |= 0x40000000;
    }
    e = self->e218;
    if (self->w204 < 0) {
        j = 0;
        goto cond;
    body:
        if (!e->f90) {
            self->w204 = j;
            goto done;
        }
        j++;
        e++;
    cond:
        if (j < n) goto body;
    }
done:
    self->w214 = self->w204;
    UiList_SetScrollAndSelection(self->o, 0, self->w214, 0);
    r = ItemInfo_GetDetailView();
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    h = self->e218[t].h8e;
    if (r != 4) {
        ItemInfo_ShowAbilityCategory(h);
    } else if (r == 4) {
        ItemInfo_SetAbilityCategory(h);
    }
    return 0;
}
