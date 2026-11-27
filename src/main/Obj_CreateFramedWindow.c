#include "types.h"
#pragma opt_propagation off
#pragma opt_loop_invariants off
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 pad0[6]; u8 b6; u8 pad1[9]; u8 b10; u8 b11; u16 h12; u8 pad2[0x24]; s32 f38; } Tab;
typedef struct {
    u8 a0, a1, a2, a3, a4, a5, a6, a7;
    s32 w8, wc, w10, w14, w18, w1c, w20, w24;
} Ent;
typedef struct {
    s32 h;
    s16 w4, w6;
    s32 w8, wc;
    s32 w10, w14;
    s16 h18, h1a, h1c, h1e;
    u8 b20;
    u8 pad21[3];
    s32 w24, w28, w2c, w30, w34, w38, w3c, w40, w44, w48, w4c, w50, w54;
    u8 b58;
    u8 pad59[3];
} Sub;
typedef struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 b7 : 1; u32 b8 : 1; u32 b9 : 1; u32 b10 : 1; u32 b11 : 1; u32 b12 : 1; u32 b13 : 1; u32 rest : 18; } Bits;
typedef struct {
    u8 pad0[8];
    u32 id;
    s32 kind;
    s16 x10;
    s16 x12;
    u16 w14;
    u8 b16;
    u8 pad17;
    Ent e[9];
    u8 pad180[0x180 - 0x180];
    s32 f180, f184, f188, f18c, f190;
    s16 x194pad;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
    u8 pad1ac[0x1b0 - 0x1ac];
    Sub s1;
    Sub s2;
    u8 pad268[0x270 - 0x268];
    Bits fl270;
    u8 pad274[0x354 - 0x274];
    s16 x354[10];
    s16 x368[10];
    u8 pad37c[0x37c - 0x37c];
    s32 f37c, f380;
    u8 pad384[0x388 - 0x384];
    s32 f388;
    Bits fl38c;
} Obj;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fc;
    s16 s10;
    s16 s12;
    u8 b14;
    u8 b15;
    u8 pad16[2];
    s32 f18;
    u8 pad1c[4];
    Bits f20;
} Par;
typedef struct { u8 pad[4]; struct { u8 pad[8]; s32 cnt; } *list; } G;

extern const u8 gObjStandardFramedWindowTextureNameStorage[], gObjFullWidthFramedWindowTextureNameStorage[];
extern G gObjManager;
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(Obj *);
extern void Obj_SetUpdateEnabled(Obj *, s32);
extern void Obj_SetDrawEnabled(Obj *, s32);
extern Tab *UiTexture_FindWindowTitle(s32);
extern Rect *UiTexture_GetWindowTitleRect(s32);
extern s32 Obj_GetWindowPaletteIndex(void);
extern s32 UiTexture_GetPaletteAddress(Tab *, s32);
extern void *UiTexture_FindByName(const u8 *);
extern Rect *UiTexture_GetRect(void *, s32);
extern void DList_Append(Obj *, void *);

#pragma opt_strength_reduction off
#pragma opt_common_subs off
#pragma opt_lifetimes off
Obj *Obj_CreateFramedWindow(Par *p, u32 a, s32 b)
{
    Obj *o;
    s32 x;
    Sub *s;
    Tab *t1;
    s32 h;
    s32 y, hs, q, hh;
    Rect *r;
    s32 i, j, k;
    Tab *t;
    Rect *arr[9];
    o = (Obj *)Mem_AllocSigned(3, 0x390);
    MI_CpuFill8(o, 0, 0x390);
    o->f37c = p->f0;
    o->f380 = p->f8;
    o->f388 = p->fc;
    Obj_InitBaseState(o);
    o->fl270.b13 = p->f20.b12;
    o->s1.h = p->f18;
    if (o->s1.h != 0) {
        s32 hh1;
        s32 w;
        s = &o->s1;
        t1 = UiTexture_FindWindowTitle(o->s1.h);
        r = UiTexture_GetWindowTitleRect(o->s1.h);
        x = (r ? r->x : 0) << 12;
        y = (r ? r->y : 0) << 12;
        w = (r ? r->w : 0) << 12;
        h = r ? r->h : 0;
        hs = h << 12;
        s->w24 = t1->b6;
        s->w28 = t1->b10;
        s->w2c = t1->b11;
        s->w30 = t1->f38;
        q = Obj_GetWindowPaletteIndex();
        hh1 = t1->h12;
        s->w34 = q * hh1 + UiTexture_GetPaletteAddress(t1, 0);
        s->w38 = x;
        s->w48 = y;
        s->w3c = x;
        s->w4c = y + (h << 12);
        s->w40 = x + w;
        s->w50 = y + (h << 12);
        s->w44 = x + w;
        s->w54 = y;
        s->w4 = 6;
        s->w6 = 2;
        s->w8 = 100;
        s->w10 = w;
        s->w14 = hs;
        s->h18 = 0x7fff;
        s->h1a = 0x7fff;
        s->h1c = 0x7fff;
        s->h1e = 0x7fff;
        s->b20 = 0x1f;
    }
    o->id = gObjManager.list->cnt;
    o->kind = 1;
    switch (o->f37c) {
    case 0:
        o->w14 = p->b14;
        o->b16 = p->b15;
        break;
    case 1:
        q = p->b14;
        if (q <= a) q = a;
        o->w14 = q + 0x10;
        if (o->s1.h == 0) o->b16 = (b << 4) + 8;
        else o->b16 = (b << 4) + 0x11;
        break;
    case 2:
        q = p->b14;
        if (q <= a) q = a;
        o->w14 = q + 0x10;
        o->b16 = p->b15;
        break;
    case 3:
        o->w14 = p->b14;
        if (o->s1.h == 0) o->b16 = (b << 4) + 8;
        else o->b16 = (b << 4) + 0x11;
        break;
    }
    q = p->s10;
    if (q != 0x7fff) o->x10 = q;
    else o->x10 = (0x100 - o->w14) >> 1;
    q = p->s12;
    if (q == 0x7fff) {
        o->x12 = (0xc0 - o->b16) >> 1;
    } else {
        switch (p->f4) {
        case 0:
        case 1:
            o->x12 = q;
            break;
        case 2:
        case 3:
            o->x12 = 0xc0 - o->b16 + q;
            break;
        }
    }
    if (o->f388 != 1) {
        if (o->f388 == 0) {
            t = UiTexture_FindByName(gObjStandardFramedWindowTextureNameStorage);
            arr[0] = UiTexture_GetRect(t, 0);
            arr[1] = UiTexture_GetRect(t, 1);
            arr[2] = UiTexture_GetRect(t, 2);
            arr[3] = UiTexture_GetRect(t, 3);
            arr[4] = UiTexture_GetRect(t, 4);
            arr[5] = UiTexture_GetRect(t, 5);
            arr[6] = UiTexture_GetRect(t, 6);
            arr[7] = UiTexture_GetRect(t, 7);
            arr[8] = UiTexture_GetRect(t, 8);
        } else if (o->f388 == 2) {
            o->x10 = 0;
            o->w14 = 0x100;
            *(u32 *)&p->f20 |= 4;
            t = UiTexture_FindByName(gObjFullWidthFramedWindowTextureNameStorage);
            arr[0] = UiTexture_GetRect(t, 0);
            arr[1] = UiTexture_GetRect(t, 1);
            arr[2] = UiTexture_GetRect(t, 2);
            arr[3] = UiTexture_GetRect(t, 3);
            arr[4] = UiTexture_GetRect(t, 4);
            arr[5] = UiTexture_GetRect(t, 5);
            arr[6] = UiTexture_GetRect(t, 6);
            arr[7] = UiTexture_GetRect(t, 7);
            arr[8] = UiTexture_GetRect(t, 8);
        }
        i = 0;
        goto c1;
b1:
        { s32 off = i * 0x28;
        Rect *rr;
        ((Ent *)((u8 *)o + off + 0x18))->a0 = 1;
        rr = arr[i];
        ((Ent *)((u8 *)o + off + 0x18))->a3 = rr ? rr->w : 0;
        ((Ent *)((u8 *)o + off + 0x18))->a4 = rr ? rr->h : 0;
        }
        i++;
c1:
        if (i < 9) goto b1;
        i = 0;
        goto c2;
b2:
        if (i != 4) {
            o->e[i].a5 = o->e[i].a3;
            o->e[i].a6 = o->e[i].a4;
        }
        i += 2;
c2:
        if (i < 9) goto b2;
        {
            s16 w3 = o->w14 - o->e[0].a5 * 2;
            s16 v;
            s32 h6;
            if (w3 < 0) w3 = 0;
            h6 = o->e[6].a6; v = o->b16 - (o->e[0].a6 + h6);
            if (v < 0) {
                o->e[0].a6 = o->b16 - h6;
                o->e[2].a6 = o->e[0].a6;
                v = 0;
            }
            o->e[4].a5 = (u8)w3;
            o->e[4].a6 = (u8)v;
            o->e[1].a5 = (u8)w3;
            o->e[1].a6 = o->e[0].a6;
            o->e[3].a5 = o->e[0].a5;
            o->e[3].a6 = (u8)v;
            o->e[5].a5 = o->e[2].a5;
            o->e[5].a6 = (u8)v;
            o->e[7].a5 = (u8)w3;
            o->e[7].a6 = o->e[6].a6;
        }
        i = 0;
        goto ci;
bi:
        j = 0;
        goto cj;
bj:
        {
        s32 off;
        k = j + i * 3;
        if (j == 0) {
            off = k * 0x28;
            *((u8 *)o + off + 0x19) = 0;
        } else {
            { u8 tt = o->e[j - 1 + i * 3].a1 + o->e[j - 1 + i * 3].a5;
            off = k * 0x28;
            *((u8 *)o + off + 0x19) = tt; }
        }
        if (i == 0) *((u8 *)o + off + 0x1a) = 0;
        else *((u8 *)o + off + 0x1a) = o->e[j + (i - 1) * 3].a2 + o->e[j + (i - 1) * 3].a6;
        }
        j++;
cj:
        if (j < 3) goto bj;
        i++;
ci:
        if (i < 3) goto bi;
        i = 0;
        goto c3;
b3:
        {
        s32 w3, h3; Rect *rr;
        rr = arr[i];
        x = (rr ? rr->x : 0) << 12;
        y = (rr ? rr->y : 0) << 12;
        w3 = o->e[i].a3;
        h3 = o->e[i].a4;
        o->e[i].w8 = x;
        o->e[i].w18 = y;
        o->e[i].wc = x;
        o->e[i].w1c = y + (h3 << 12);
        o->e[i].w10 = x + (w3 << 12);
        o->e[i].w20 = y + (h3 << 12);
        o->e[i].w14 = x + (w3 << 12);
        o->e[i].w24 = y;
        }
        i++;
c3:
        if (i < 9) goto b3;
        o->f180 = t->b6;
        o->f184 = t->b10;
        o->f188 = t->b11;
        o->f18c = t->f38;
        q = Obj_GetWindowPaletteIndex();
        hh = t->h12;
        o->f190 = q * hh + UiTexture_GetPaletteAddress(t, 0);
    }
    Obj_SetUpdateEnabled(o, 0);
    Obj_SetDrawEnabled(o, 0);
    o->x194pad = 0;
    o->f1a0 = 0;
    if (o->f380 == 1) o->f1a8 = 0;
    else o->f1a8 = 0x1000;
    o->fl270.b11 = p->f20.b10;
    o->fl270.b5 = p->f20.b0;
    o->fl270.b6 = p->f20.b1;
    o->fl270.b7 = p->f20.b2;
    o->fl270.b8 = p->f20.b6;
    o->fl270.b9 = p->f20.b7;
    o->fl270.b12 = p->f20.b11;
    o->fl38c.b0 = p->f20.b5;
    o->fl38c.b1 = p->f20.b9;
    i = 0;
    goto clast;
blast:
    o->x354[i] = -1;
    o->x368[i] = -1;
    i++;
clast:
    if (i < 10) goto blast;
    DList_Append(o, gObjManager.list);
    gObjManager.list->cnt++;
    return o;
}
