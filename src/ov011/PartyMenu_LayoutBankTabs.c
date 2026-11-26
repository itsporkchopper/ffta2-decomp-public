#include "types.h"

typedef struct {
    u32 w0;
    u32 w4;
    u32 w8;
    s16 hc;
    s16 he;
    u16 h10;
    u16 h12;
} E;

typedef struct {
    E *p[8];
    E *q[8];
    u8 pad[0x40 - 0x40];
    u8 f40[1];
} St;

typedef struct {
    u8 pad[0x990];
    s16 h990;
    u8 pad2[0x998 - 0x992];
} Bank;

typedef struct {
    s8 bank;
    s8 n;
    u8 pad[6];
    Bank banks[8];
} St2;

typedef struct { u8 pad[0x218]; St2 *st; } Obj2;

typedef struct {
    u8 pad[0x1c];
    s16 h1c;
    s16 h1e;
    u8 padx[4];
    u8 f24[0x1d4 - 0x24];
    Obj2 *f1d4;
    u8 pad2[0x218 - 0x1d8];
    St *st;
} Obj;

extern void *UiElement_FindById(void *, u32);
extern s32 UiElement_GetLayoutRelativeX(void *);
extern void HitRects_Add(void *, void *, u32);
extern void UiText_SetMessage(void *, u32, u32);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
void PartyMenu_LayoutBankTabs(Obj *o, s32 sel, s32 flag)
{
    St *st;
    E **q;
    Bank *bank;
    s32 i;
    s32 x;
    s32 y;
    void *w;
    St2 *st2;
    s32 v[4];

    st = o->st;
    st2 = o->f1d4->st;
    x = 0;
    y = 0;
    q = st->q;
    w = UiElement_FindById(o->f24, 0x1f);
    i = st2->n - 1;
    goto cond1;
body1:
    bank = &st2->banks[i];
    {
        E *e = st->p[i];
        e->hc = x + UiElement_GetLayoutRelativeX(e);
    }
    if (bank->h990 == 0 && i > 0) {
        x += UiElement_GetLayoutRelativeX(st->p[i]) - UiElement_GetLayoutRelativeX(st->p[i - 1]);
    }
    {
        E *e = q[i];
        e->hc = y + UiElement_GetLayoutRelativeX(e);
    }
    if (bank->h990 == 0 && i > 0) {
        y += UiElement_GetLayoutRelativeX(q[i]) - UiElement_GetLayoutRelativeX(q[i - 1]);
    }
    i--;
cond1:
    if (i >= 0) goto body1;

    i = 0;
    goto cond2;
body2:
    bank = &st2->banks[i];
    if (flag != 0) {
        if (bank->h990 != 0) {
            v[0] = o->h1c + st->p[i]->hc;
            v[1] = o->h1e + st->p[i]->he;
            v[2] = v[0] + st->p[i]->h10;
            v[3] = v[1] + st->p[i]->h12;
        } else {
            v[0] = -16;
            v[1] = -16;
            v[2] = -16;
            v[3] = -16;
        }
        HitRects_Add(st->f40, v, 4);
    }
    if (sel == i) {
        *(volatile u32 *)&st->p[i]->w8 |= 0x400000;
        q[i]->w8 &= ~0x400000;
        UiText_SetMessage(w, (u16)(i + 0x4656), 0);
    } else if (bank->h990 != 0) {
        st->p[i]->w8 &= ~0x400000;
        q[i]->w8 |= 0x400000;
    } else {
        st->p[i]->w8 &= ~0x400000;
        q[i]->w8 &= ~0x400000;
    }
    i++;
cond2:
    if (i < st2->n) goto body2;
}
