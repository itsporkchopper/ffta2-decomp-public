#include "types.h"

typedef struct {
    u32 *p[8];
    u32 *q[8];
} St;

typedef struct {
    s8 bank;
    s8 n;
} St2;

typedef struct { u8 pad[0x218]; St2 *st; } Obj2;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x1d4 - 0x24];
    Obj2 *f1d4;
    u8 pad2[0x218 - 0x1d8];
    St *st;
} Obj;

extern void PartyMenu_EnsureAndClearWindowStorage(void *, u32);
extern void HitRects_Init(void *);
extern u32 *UiElement_FindById(void *, u32);
extern void PartyMenu_LayoutBankTabs(void *, s32, u32);
extern s32 PartyMenu_CountNonemptyBanks(void *);

s32 PartyMenu_InitializeBankTabsPanel(Obj *o)
{
    u32 **q;
    St *st;
    St2 *st2;
    s32 i;

    PartyMenu_EnsureAndClearWindowStorage(o, 0x184);
    st = o->st;
    HitRects_Init((u8 *)st + 0x40);
    q = st->q;
    st->p[0] = UiElement_FindById(o->f24, 8);
    st->q[0] = UiElement_FindById(o->f24, 9);
    st->p[1] = UiElement_FindById(o->f24, 0xb);
    q[1] = UiElement_FindById(o->f24, 0xc);
    st->p[2] = UiElement_FindById(o->f24, 0xe);
    q[2] = UiElement_FindById(o->f24, 0xf);
    st->p[3] = UiElement_FindById(o->f24, 0x11);
    q[3] = UiElement_FindById(o->f24, 0x12);
    st->p[4] = UiElement_FindById(o->f24, 0x14);
    q[4] = UiElement_FindById(o->f24, 0x15);
    st->p[5] = UiElement_FindById(o->f24, 0x17);
    q[5] = UiElement_FindById(o->f24, 0x18);
    st->p[6] = UiElement_FindById(o->f24, 0x1a);
    q[6] = UiElement_FindById(o->f24, 0x1b);
    st->p[7] = UiElement_FindById(o->f24, 0x1d);
    q[7] = UiElement_FindById(o->f24, 0x1e);
    st2 = o->f1d4->st;
    i = 0;
    goto cond;
body:
    st->p[i][2] &= ~0x400000;
    q[i][2] &= ~0x400000;
    i++;
cond:
    if (i < st2->n) goto body;
    PartyMenu_LayoutBankTabs(o, st2->bank, 1);
    if (PartyMenu_CountNonemptyBanks(o->f1d4) <= 1) {
        u32 *w = UiElement_FindById(o->f24, 4);
        w[2] &= ~0x400000;
        w = UiElement_FindById(o->f24, 5);
        w[2] &= ~0x400000;
    } else {
        u32 *w = UiElement_FindById(o->f24, 4);
        w[2] |= 0x400000;
        w = UiElement_FindById(o->f24, 5);
        w[2] |= 0x400000;
    }
    return 0;
}
