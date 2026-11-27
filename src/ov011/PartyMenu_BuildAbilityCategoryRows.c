#include "types.h"

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u16 h8e;
    u32 f90 : 1;
    u32 g90 : 1;
    u32 pad90 : 30;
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
    u8 pad0[0x5ec];
    u16 hec;
} Q;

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
extern void MI_CpuFill8(void *, s32, s32);
extern u16 Unit_GetProperty(void *, s32);
extern void *Msg_GetString(s32, s32, s32);
extern s32 Unit_HasFixedLoadoutAbilityGroup(void *);
extern s32 PartyMenu_GetEntryMode(void);
extern s32 BattleSlot_GetProperty(void *, s32);
extern void UiList_ConfigureGrid(void *, s32, s16, s32);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern void PartyMenu_SizeListWindowToRows(Self *, s32, s32, s32);

u32 PartyMenu_BuildAbilityCategoryRows(Self *self) {
    E *e;
    void *obj;
    u32 n;
    s32 t;
    s32 u;
    obj = PartyMenu_GetSelectedEntry(self);
    e = self->e218;
    MI_CpuFill8(e, 0, 0x2e4);
    e->h8c = Unit_GetProperty(obj, 0xa);
    *(void **)((u8 *)e + 0x88) = Msg_GetString((u16)(e->h8c + 0x7d0), 0, 0);
    e->h8e = 0x60;
    if (self->q->hec == 5) {
        e->f90 = 1;
        e->g90 = 1;
    }
    e[1].h8c = Unit_GetProperty(obj, 0xb);
    *(void **)((u8 *)e + 0x94 + 0x88) = Msg_GetString((u16)(e[1].h8c + 0x7d0), 0, 0);
    e[1].h8e = 0x61;
    e += 2;
    if (Unit_HasFixedLoadoutAbilityGroup(obj) != 0) {
        e->h8c = 0x56;
        *(void **)((u8 *)e + 0x88) = Msg_GetString((u16)(e->h8c + 0x7d0), 0, 0);
        e->h8e = 0x62;
        if (self->q->hec == 5) {
            e->f90 = 1;
            e->g90 = 1;
        }
        e++;
    }
    e->h8c = Unit_GetProperty(obj, 0x28);
    *(void **)((u8 *)e + 0x88) = Msg_GetString((u16)(e->h8c + 0xbb8), 0, 0);
    e->h8e = 0x63;
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        void *p = (void *)Unit_GetProperty(obj, 1);
        if (p != 0 && (BattleSlot_GetProperty(p, 0x38) & 0x2000)) {
            e->f90 = 1;
        }
    }
    e[1].h8c = Unit_GetProperty(obj, 0x29);
    *(void **)((u8 *)e + 0x94 + 0x88) = Msg_GetString((u16)(e[1].h8c + 0xbb8), 0, 0);
    e[1].h8e = 0x64;
    n = ((u32)(e + 2) - (u32)self->e218) / 0x94;
    UiList_ConfigureGrid(self->o, self->o->h9e, (u16)n, 0);
    if (self->o == 0) {
        t = 0;
    } else {
        t = self->o->ha8 + self->o->ha2 + self->o->h9e * (self->o->ha6 + self->o->ha4);
    }
    u = self->o != 0 ? self->o->ha0 : 0;
    if (t >= u) {
        UiList_SetScrollAndSelection(self->o, 0, (self->o != 0 ? self->o->ha0 : 0) - 1, 0);
    }
    if (!self->f11) {
        PartyMenu_SizeListWindowToRows(self, n, 8, 0);
    }
    return n;
}
