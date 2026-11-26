#include "types.h"

typedef struct O O;
struct O {
    u8 pad0[0x24];
    u8 x24[0x7c - 0x24];
    O *p7c;
    u8 pad80[0xae - 0x80];
    u16 hae;
    u8 padb0[0xc4 - 0xb0];
    u32 fl;
};

typedef struct {
    u8 pad0[0x88];
    void *p88;
    u8 pad8c[0x94 - 0x8c];
} E;

typedef struct {
    void *p;
    u32 w;
} E8;

typedef struct {
    u8 pad0[0x20];
    u16 h20;
    u16 h22;
    s16 *p24;
    u8 pad28[0x7c - 0x28];
    O *o;
    u8 pad80[0x88 - 0x80];
    u8 x88[0x218 - 0x88];
    void *p218;
} Self;

extern s32 Text_GetLineWidth(void *, s32);
extern u8 *UiElement_FindById(void *, s32);
extern s32 UiElement_GetLayoutRelativeX(void);
extern s32 func_020e0ea0(s32);
extern void UiObj_SetRect(void *, s16, s16, u16, u16);
extern void UiList_RebuildHitRects(void *, void *, s32, s32);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
void PartyMenu_SizeListWindowToRows(Self *self, s32 n, s32 idx, s32 flag) {
    s32 i;
    s32 m = 0x58;
    s32 k;
    s16 x;
    s32 *q;
    u16 h22;
    if (flag != 0) {
        m = 0x6c;
    }
    k = i = 0;
    goto cond;
body:
    {
        s32 r;
        void *v;
        if (flag != 0) {
            v = ((E8 *)self->p218)[i].p;
        } else {
            v = ((E *)self->p218)[i].p88;
        }
        r = Text_GetLineWidth(v, k);
        if (i == 5 && flag == 0) {
            r = (s16)(r - 0x10);
        }
        if (r > m) {
            m = r;
        }
        i++;
    }
cond:
    if (i < n) goto body;
    m += 8;
    m = (s16)m;
    {
        O *o = self->o;
        if (o != 0) {
            o->fl = (o->fl & ~3) | 1;
            o->hae = m;
        }
    }
    {
        O *p = self->o ? self->o->p7c : 0;
        q = *(s32 **)(UiElement_FindById(p->x24, idx) + 4);
    }
    {
        s32 t = UiElement_GetLayoutRelativeX();
        s32 a = *(s16 *)(*(u8 **)q + 4);
        s32 b = self->p24[2];
        h22 = self->h22;
        x = m + (s16)(a + t - b);
    }
    {
        s32 t = func_020e0ea0(0);
        UiObj_SetRect(self, (s16)(0x100 - x), (s16)(t - h22 - 1), self->h20, h22);
    }
    UiList_RebuildHitRects(self->o, self->x88, 0xffff, 0);
}
