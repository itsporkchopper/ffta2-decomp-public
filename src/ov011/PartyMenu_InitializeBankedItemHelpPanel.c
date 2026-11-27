#include "types.h"

typedef struct {
    u16 *a;
    u32 b;
    u32 c;
    u32 d;
} Slot;

typedef struct {
    Slot s[0x90];
    u8 order[0x90];
    u8 tail[8];
} Bank;

typedef struct {
    s8 bank;
    u8 pad[7];
    Bank banks[8];
} St2;

typedef struct {
    void *p[4];
    u8 pad[0x50 - 0x10];
    u32 w50;
} St;

typedef struct { u8 pad[0x7c]; u8 *sub; u8 pad2[0x218 - 0x80]; St2 *st; } Obj2;

typedef struct {
    u8 pad[0x24];
    u8 f24[0x1d4 - 0x24];
    Obj2 *f1d4;
    u8 pad2[0x218 - 0x1d8];
    St *st;
} Obj;

extern void PartyMenu_EnsureAndClearWindowStorage(void *, u32);
extern u32 Heap_AllocById(u32, u32);
extern u32 *UiElement_FindById(void *, u32);
extern s32 PartyMenu_GetEntryMode(void);
extern void PartyMenu_UpdateBankedItemHelp(void *, u32);

s32 PartyMenu_InitializeBankedItemHelpPanel(Obj *o)
{
    St *st;
    St2 *st2;
    Bank *bank;
    Obj2 *p;
    u8 *s;
    s32 v;
    u16 *a;

    PartyMenu_EnsureAndClearWindowStorage(o, 0x54);
    st = o->st;
    st->w50 = Heap_AllocById(1, 0x3200);
    st->p[0] = UiElement_FindById(o->f24, 0xa);
    st->p[1] = UiElement_FindById(o->f24, 0xb);
    st->p[2] = UiElement_FindById(o->f24, 0xc);
    st->p[3] = UiElement_FindById(o->f24, 0xd);
    if (PartyMenu_GetEntryMode() == 7) {
        u32 *w = UiElement_FindById(o->f24, 0xe);
        w[2] |= 0x40000000;
    }
    p = o->f1d4;
    st2 = p->st;
    bank = &st2->banks[st2->bank];
    s = p->sub;
    if (s == 0) {
        v = 0;
    } else {
        v = *(s16 *)(s + 0x9e) * (*(s16 *)(s + 0xa6) + *(s16 *)(s + 0xa4))
            + (*(s16 *)(s + 0xa8) + *(s16 *)(s + 0xa2));
    }
    a = bank->s[bank->order[v]].a;
    PartyMenu_UpdateBankedItemHelp(o, a != 0 ? *a : 0);
    return 0;
}
