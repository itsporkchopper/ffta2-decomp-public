#include "types.h"

typedef struct {
    u8 pad0[0xa];
    s16 ha;
    u8 padc[2];
    s16 he;
} S;

typedef struct {
    S *s0;
    u8 pad4[0x8 - 0x4];
    u32 w8;
    u8 padc[2];
    u16 he;
    u8 pad10[2];
    u16 h12;
} P;

typedef struct {
    u8 pad0[0x8c];
    u16 h8c;
    u8 pad8e[0x94 - 0x8e];
} E;

typedef struct {
    u8 pad0[0x9e];
    s16 h9e;
    u8 pada0[2];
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
    u8 pad0[0xa];
    u16 ha;
} P80;

typedef struct {
    u8 pad0[0x22];
    u16 h22;
    u8 pad24[0x7c - 0x24];
    O *o;
    P80 *p80;
    Q *q;
    u8 pad88[0x204 - 0x88];
    s32 w204;
    u8 pad208[0x214 - 0x208];
    s32 w214;
    E *e218;
} Self;

extern s32 PartyMenu_GetEntryMode(void);
extern void UiWindow_ShowComparisonNumber(s32, s32);
extern void UiWindow_GetOrCreateNumericWindowWithDefaults(s32);
extern void UiTextPanel_SetGroupOffset(s32, s32, s32);
extern void PartyMenu_ShowSharedMessagePanelIfNeeded(Self *);
extern void PartyMenu_ShowMessagePanelForView(Self *, s32, s32);
extern s32 PartyMenu_EnsureAndClearWindowStorage(Self *, s32);
extern P *UiElement_FindById(void *, s32);
extern void UiList_ConfigureMinimumRowsAndItemCount(void *, s32);
extern s32 PartyMenu_BuildEquipmentSlotRows(Self *);
extern void UiList_SetScrollAndSelection(void *, s32, s32, s32);
extern s32 ItemInfo_GetDetailView(void);
extern void ItemInfo_ShowItemComparison(u16);
extern void ItemInfo_SetComparisonItem(u16);

#pragma opt_lifetimes off
s32 PartyMenu_PrepareEquipmentComparisonList(Self *self) {
    P *B[3];
    P *A[3];
    s32 j;
    s32 t;
    E *e;
    s32 r;
    if (PartyMenu_GetEntryMode() == 5) {
        UiWindow_ShowComparisonNumber(0, -0xe);
        UiWindow_GetOrCreateNumericWindowWithDefaults(0);
        UiTextPanel_SetGroupOffset(0, 0, -0x20);
    }
    PartyMenu_ShowSharedMessagePanelIfNeeded(self);
    PartyMenu_ShowMessagePanelForView(self, 3, 0x23c0);
    PartyMenu_ShowMessagePanelForView(self, 0x14, 0x23c0);
    PartyMenu_EnsureAndClearWindowStorage(self, 0x378);
    if (PartyMenu_GetEntryMode() == 3 || PartyMenu_GetEntryMode() == 6) {
        P *p = UiElement_FindById((u8 *)self + 0x24, 0xe);
        p->w8 |= 0x40000000;
    }
    A[0] = UiElement_FindById((u8 *)self + 0x24, 4);
    A[1] = UiElement_FindById((u8 *)self + 0x24, 5);
    A[2] = UiElement_FindById((u8 *)self + 0x24, 6);
    B[0] = UiElement_FindById((u8 *)self + 0x24, 7);
    B[1] = UiElement_FindById((u8 *)self + 0x24, 8);
    B[2] = UiElement_FindById((u8 *)self + 0x24, 9);
    if (self->q->hec == 0x14 || self->q->hec == 3) {
        j = 0;
        goto c1;
    b1:
        {
            P *p = A[j];
            j++;
            p->h12 = p->s0->he + 0x13;
        }
    c1:
        if (j < 3) goto b1;
        j = 0;
        goto c2;
    b2:
        {
            P *p = B[j];
            j++;
            p->he = p->s0->ha + 0x13;
        }
    c2:
        if (j < 3) goto b2;
        self->h22 = self->p80->ha + 0x13;
        UiList_ConfigureMinimumRowsAndItemCount(self->o, 6);
    } else {
        j = 0;
        goto c3;
    b3:
        {
            P *p = A[j];
            j++;
            p->h12 = p->s0->he;
        }
    c3:
        if (j < 3) goto b3;
        j = 0;
        goto c4;
    b4:
        {
            P *p = B[j];
            j++;
            p->he = p->s0->ha;
        }
    c4:
        if (j < 3) goto b4;
        self->h22 = self->p80->ha;
        UiList_ConfigureMinimumRowsAndItemCount(self->o, 5);
    }
    PartyMenu_BuildEquipmentSlotRows(self);
    if (self->w204 < 0) {
        self->w204 = 0;
    }
    self->w214 = self->w204;
    UiList_SetScrollAndSelection(self->o, 0, self->w214, 0);
    {
        O *o = self->o;
        if (o == 0) {
            t = 0;
        } else {
            t = o->ha8 + o->ha2 + o->h9e * (o->ha6 + o->ha4);
        }
    }
    e = &self->e218[t];
    r = ItemInfo_GetDetailView();
    if (r != 2) {
        ItemInfo_ShowItemComparison(e->h8c);
    } else if (r == 2) {
        ItemInfo_SetComparisonItem(e->h8c);
    }
    return 0;
}
