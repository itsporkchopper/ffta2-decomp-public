#pragma opt_strength_reduction off
#include "types.h"
#pragma opt_lifetimes off
typedef struct { u16 x, y, w, h; } Rect;
typedef struct { u8 pad0[6]; u8 b6; u8 pad1[9]; u8 b10; u8 b11; u8 pad2[0x26]; s32 f38; } Tab;
typedef struct {
    u8 a0, a1, a2, a3, a4, a5, a6, a7;
    s32 w8, wc, w10, w14, w18, w1c, w20, w24;
} Ent;
typedef struct {
    u8 pad0[8];
    u32 id;
    s32 kind;
    s16 x10;
    s16 x12;
    u16 w14;
    u8 b16;
    u8 pad17;
    Ent e[2];
    u8 pad68[0x180 - 0x68];
    s32 f180, f184, f188, f18c, f190;
    u8 pad194[0x194 - 0x194];
    s16 x194;
    u8 pad196[0x1a0 - 0x196];
    s32 f1a0;
    s32 f1a4;
    s32 f1a8;
    u8 pad1ac[0x270 - 0x1ac];
    struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 b4 : 1; u32 b5 : 1; u32 b6 : 1; u32 rest : 25; } fl270;
    u8 pad274[0x350 - 0x274];
    struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 rest : 28; } fl350;
    s16 x354[3];
    s16 pad35a;
    s32 f35c;
    s32 f360;
} Obj;
typedef struct {
    s32 f0;
    s16 f4;
    s16 pad6;
    s32 f8;
    s32 fc;
    u8 f10;
    u8 pad11[3];
    struct { u32 b0 : 1; u32 b1 : 1; u32 b2 : 1; u32 b3 : 1; u32 rest : 28; } f14;
} Par;
typedef struct { u8 pad[4]; struct { u8 pad[8]; s32 cnt; } *list; } G;

extern const u8 gObjSideSlidingMessageWindowTextureKeyStorage[];
extern G gObjManager;
extern Tab *UiTexture_FindByName(const u8 *);
extern Rect *UiTexture_GetRect(Tab *, s32);
extern void *Mem_AllocSigned(s32, s32);
extern void MI_CpuFill8(void *, s32, s32);
extern void Obj_InitBaseState(Obj *);
extern void Obj_RequestOpen(Obj *);
extern void DList_Append(Obj *, void *);
extern void Obj_SetMessageWindowText(Obj *, u8 *, s32);
extern s32 UiTexture_GetPaletteAddress(Tab *, s32);

s32 Obj_CreateSideSlidingMessageWindow(Par *p0, u8 *q0)
{
    s32 i;
    s32 a, b, c, d;
    Tab *t;
    Rect *r5;
    Rect *r6;
    Obj *o;
    u8 *q;
    Par *p;
    q = q0;
    p = p0;
    t = UiTexture_FindByName(gObjSideSlidingMessageWindowTextureKeyStorage);
    r5 = UiTexture_GetRect(t, 0);
    r6 = UiTexture_GetRect(t, 1);
    o = (Obj *)Mem_AllocSigned(3, 0x368);
    MI_CpuFill8(o, 0, 0x368);
    o->f35c = p->f0;
    o->f360 = p->f8;
    Obj_InitBaseState(o);
    o->id = gObjManager.list->cnt;
    o->kind = 0;
    if (p->f10 == 0) {
        if (o->f360 != 0) o->w14 = q[0] + 0x54;
        else o->w14 = q[0] + 0x1c;
    } else {
        o->w14 = p->f10;
    }
    if (o->w14 < 0x88) o->w14 = 0x88;
    o->b16 = 0x40;
    switch (o->f35c) {
    case 0:
        o->x10 = -o->w14;
        o->x12 = p->f4;
        break;
    case 2:
        o->x10 = -o->w14;
        o->x12 = 0xc0 - o->b16 + p->f4;
        break;
    case 1:
        o->x10 = 0x100;
        o->x12 = p->f4;
        break;
    case 3:
        o->x10 = 0x100;
        o->x12 = 0xc0 - o->b16 + p->f4;
        break;
    }
    i = 0;
    goto c1;
b1:
    o->e[i].a0 = 1;
    i++;
c1:
    if (i < 2) goto b1;
    o->e[0].a3 = r6 ? r6->w : 0;
    o->e[0].a4 = r6 ? r6->h : 0;
    o->e[1].a3 = r5 ? r5->w : 0;
    o->e[1].a4 = r5 ? r5->h : 0;
    o->e[1].a5 = o->e[1].a3;
    o->e[1].a6 = o->e[1].a4;
    o->e[0].a5 = o->w14 - o->e[1].a5;
    o->e[0].a6 = o->e[0].a4;
    switch (o->f35c) {
    case 0:
    case 2:
        o->e[0].a1 = 0;
        o->e[1].a1 = o->e[0].a5;
        break;
    case 1:
    case 3:
        o->e[0].a1 = o->e[1].a5;
        o->e[1].a1 = 0;
        break;
    }
    o->e[0].a2 = 0;
    o->e[1].a2 = 0;
    a = (r6 ? r6->x : 0) << 12;
    b = (r6 ? r6->y : 0) << 12;
    c = r6 ? r6->w : 0;
    d = r6 ? r6->h : 0;
    o->e[0].w8 = a;
    o->e[0].wc = a;
    o->e[0].w1c = b + (d << 12);
    o->e[0].w10 = a + (c << 12);
    o->e[0].w20 = b + (d << 12);
    o->e[0].w14 = a + (c << 12);
    o->e[0].w24 = b;
    a = (r5 ? r5->x : 0) << 12;
    b = (r5 ? r5->y : 0) << 12;
    c = r5 ? r5->w : 0;
    d = r5 ? r5->h : 0;
    o->e[1].w18 = b;
    o->e[1].w1c = b + (d << 12);
    o->e[1].w20 = b + (d << 12);
    o->e[1].w24 = b;
    switch (o->f35c) {
    case 0:
    case 2:
        o->e[1].w8 = a + (c << 12);
        o->e[1].wc = a + (c << 12);
        o->e[1].w10 = a;
        o->e[1].w14 = a;
        break;
    case 1:
    case 3:
        o->e[1].w8 = a;
        o->e[1].wc = a;
        o->e[1].w10 = a + (c << 12);
        o->e[1].w14 = a + (c << 12);
        break;
    }
    o->f180 = t->b6;
    o->f184 = t->b10;
    o->f188 = t->b11;
    o->f18c = t->f38;
    o->f190 = UiTexture_GetPaletteAddress(t, 0);
    o->fl270.b1 = 1;
    o->fl270.b2 = 1;
    o->fl270.b5 = p->f14.b1;
    o->fl270.b6 = p->f14.b2;
    o->x194 = 0;
    o->f1a0 = 0;
    Obj_RequestOpen(o);
    o->f1a8 = 0x1000;
    i = 0;
    goto c3;
b3:
    o->x354[i] = -1;
    i++;
c3:
    if (i < 3) goto b3;
    DList_Append(o, gObjManager.list);
    gObjManager.list->cnt++;
    Obj_SetMessageWindowText(o, q, p->fc);
    o->fl350.b1 = p->f14.b0;
    o->fl350.b3 = p->f14.b3;
    return o->id;
}
