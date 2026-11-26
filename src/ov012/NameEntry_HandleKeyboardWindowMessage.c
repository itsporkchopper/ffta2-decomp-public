#include "types.h"
#pragma opt_propagation off

typedef struct C {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u16 w;
    u16 h;
    u8 pad1[0x7c - 0x24];
    u8 *p7c;
    u8 pad2[0xa0 - 0x80];
    s16 ha0;
    u8 pad3[0xc4 - 0xa2];
    u32 c4;
} C;

typedef struct O {
    u8 pad0[0x1c];
    s16 x;
    s16 y;
    u8 pad1[0x24 - 0x20];
    u8 sub[0x80 - 0x24];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 fpad : 27;
    u8 b84;
    u8 b85;
    u8 b86;
    u8 b87;
    u8 b88;
    u8 pad2;
    s16 h8a;
    s32 w8c;
    s32 w90;
    u8 pad3[4];
    s32 g0 : 1;
    s32 g1 : 1;
    s32 g2 : 1;
    s32 gpad : 29;
    C *child;
    u32 wa0;
    s32 wa4;
    s32 wa8;
    s32 wac;
    s32 wb0;
} O;

typedef struct A {
    u8 b0;
    u8 b1;
    u8 b2;
    u8 pad;
    s32 w4;
    s32 w8;
    u32 wc;
    u32 w10;
} A;

typedef struct M {
    s32 id;
    A *arg;
    s32 w8;
} M;

typedef struct P {
    u8 pad[4];
    s16 h4;
    s16 h6;
    u16 h8;
    u16 ha;
} P;

typedef struct T {
    u16 h[8];
} T;

extern T gNameEntryKeyboardTransitions;

extern void func_020b18dc(void *, u32);
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(O *, s32, s32, u32, u32);
extern u8 *UiElement_FindById(void *, u32);
extern void UiList_SetItemDrawCallback(C *, void *);
extern void func_020b3be0(C *, u32, u32, u32);
extern u8 UiList_GetVisibleRowCount(C *);
extern u8 UiList_GetVisibleColumnCount(C *);
extern void NameEntry_SetKeyboardGridLayout(O *, u32);
extern void NameEntry_SetKeyboardGridVariant(O *, u32);
extern void NameEntry_SetKeyboardFocus(O *, s32, s32);
extern void UiObj_ConfigureTransitions(O *, T *);
extern void UiObj_ShowTree(O *);
extern void UiObj_HideTree(O *);
extern void UiObj_Destroy(O *);
extern void Sound_PlayMenuEffect(u32);
extern void UiObj_CallHandler(u32, s32 *);
extern s32 Stub_ReturnZero(O *, u32);
extern void NameEntry_PrepareKeyboardCell(void);

static inline P *func_sel(O *o, u32 x) {
    if (o == 0) return 0;
    return UiElements_BuildFromLayout(o->sub, x, 0xb, o);
}

s32 NameEntry_HandleKeyboardWindowMessage(O *o, M *m)
{
    A *a;
    P *p;
    T t;
    s32 buf[3];
    s32 q, r;
    u32 d;

    switch (m->id) {
    case 1:
        a = m->arg;
        *(u32 *)((u8 *)o + 0x98) = 0;
        o->b84 = a->b0;
        o->b85 = 4;
        o->b86 = 0;
        o->w8c = -1;
        o->w90 = -1;
        o->wa0 = a->w10;
        if (o != 0) func_020b18dc(o->sub, 2);
        p = func_sel(o, a->wc);
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        o->child = (C *)((u32 *)UiElement_FindById(o->sub, 0))[5];
        UiList_SetItemDrawCallback(o->child, NameEntry_PrepareKeyboardCell);
        func_020b3be0(o->child, 0, 0, 0);
        if (o->child != 0) o->child->c4 |= 0x40;
        o->wa4 = o->x + o->child->x;
        o->wa8 = o->y + o->child->y;
        o->wac = o->wa4 + o->child->w;
        o->wb0 = o->wa8 + o->child->h;
        o->b87 = UiList_GetVisibleRowCount(o->child);
        o->b88 = UiList_GetVisibleColumnCount(o->child);
        o->h8a = o->child ? o->child->ha0 : 0;
        NameEntry_SetKeyboardGridLayout(o, a->b1);
        NameEntry_SetKeyboardGridVariant(o, a->b2);
        NameEntry_SetKeyboardFocus(o, a->w4, a->w8);
        if (o != 0) o->g0 = 1;
        t = gNameEntryKeyboardTransitions;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
        if (o->child->p7c != 0) *(u32 *)(o->child->p7c + 0x70) = 0x4a38;
        break;
    case 5:
        o->f0 = 1;
        break;
    case 8:
        if (o->f1) {
            UiObj_HideTree(o);
            o->f1 = 0;
        }
        break;
    case 13:
        switch ((s32)m->arg) {
        case 0x8000: {
            s32 dv = o->b88;
            s32 v = m->w8;
            q = v / dv;
            r = v % dv;
            NameEntry_SetKeyboardFocus(o, q, r);
            if (!o->g2) Sound_PlayMenuEffect(8);
            o->g2 = 0;
            buf[0] = 0x13;
            buf[1] = 0;
            buf[2] = q | (r << 16);
            UiObj_CallHandler(o->wa0, buf);
            break;
        }
        case 0x8001: {
            s32 dv = o->b88;
            s32 v = m->w8;
            q = v / dv;
            r = v % dv;
            buf[0] = 0x12;
            buf[1] = q | (r << 16);
            UiObj_CallHandler(o->wa0, buf);
            break;
        }
        }
        break;
    case 6:
        o->f3 = 1;
        if (o->f4) UiObj_Destroy(o);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
