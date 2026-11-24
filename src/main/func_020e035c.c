#include "types.h"

typedef struct E {
    u8 *p0;
    u32 f4;
    u32 pad8 : 22;
    u32 fl : 1;
    u32 pad8b : 9;
    s16 h0c;
    s16 h0e;
    s16 h10;
    s16 h12;
    void *f14;
    u8 f18, f19, f1a;
} E;

typedef struct O {
    u8 pad[0x24];
    u8 sub[0x59];
    u8 f7d;
    u16 f7e;
    s16 h80;
} O;

extern struct { s32 pad[8]; O *o; } data_02131644;
extern E *UiElement_FindById(void *p, s32 n);
extern void func_020afc78(E *e, s32 a, s32 b);
extern void UiImage_SetTextureRectIndex(E *e, s32 a);
extern void UiObj_ShowTree(O *o);
extern u8 *UiTexture_GetRect(void *a, s32 b);

#pragma opt_lifetimes off
void func_020e035c(u8 v, s32 w)
{
    E *hs[3];
    s32 i;
    s32 n;
    s32 x;
    s32 pct;
    E *h;

    n = 0;
    if (data_02131644.o == 0) return;
    data_02131644.o->f7d = v;
    data_02131644.o->f7e = w;
    if (v == 0xff) {
        hs[0] = UiElement_FindById(data_02131644.o->sub, 7);
        hs[1] = UiElement_FindById(data_02131644.o->sub, 8);
        hs[2] = UiElement_FindById(data_02131644.o->sub, 9);
        i = 0;
        goto c0;
b0:
        hs[i]->fl = 1;
        UiImage_SetTextureRectIndex(hs[i], 0xd);
        i++;
c0:
        if (i < 3) goto b0;
        pct = 0;
    } else {
        if (v > 100) pct = 100;
        else pct = data_02131644.o->f7d;
        func_020afc78(UiElement_FindById(data_02131644.o->sub, 6), 0, pct);
    }
    h = UiElement_FindById(data_02131644.o->sub, 3);
    if (pct == 0) {
        h->fl = 0;
    } else {
        h->fl = 1;
        x = (*(s16 *)(h->p0 + 0xc) * pct) / 100;
        if (x == 0 && pct > 0) x = 1;
        h->h10 = x;
        *(s16 *)(UiTexture_GetRect(h->f14, h->f1a) + 4) = x;
    }
    hs[0] = UiElement_FindById(data_02131644.o->sub, 0xb);
    hs[1] = UiElement_FindById(data_02131644.o->sub, 0xc);
    hs[2] = UiElement_FindById(data_02131644.o->sub, 0xd);
    if (w == 10000) {
        i = 0;
        goto c1;
b1:
        hs[i]->fl = 1;
        UiImage_SetTextureRectIndex(hs[i], 0xd);
        i++;
c1:
        if (i < 3) goto b1;
    } else if (w == 10001) {
        i = 0;
        goto c2;
b2:
        hs[i]->fl = 1;
        UiImage_SetTextureRectIndex(hs[i], 0xe);
        i++;
c2:
        if (i < 3) goto b2;
    } else {
        if (w < 0) n = 1;
        if (w < 0) w = -w;
        w = (s16)w;
        x = 0x3e7;
        if (x >= w) x = w;
        func_020afc78(UiElement_FindById(data_02131644.o->sub, 0xa), 0, x);
    }
    h = UiElement_FindById(data_02131644.o->sub, 0xe);
    h->fl = (n != 0);
    if (n != 0) {
        if (w < 10) i = 2;
        else if (w < 100) i = 1;
        else i = 0;
        h->h0c = hs[i]->h0c - data_02131644.o->h80;
    }
    UiObj_ShowTree(data_02131644.o);
}
