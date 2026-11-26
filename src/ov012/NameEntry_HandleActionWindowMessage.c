#include "types.h"

typedef struct O {
    u8 pad0[0x24];
    u8 sub[0x80 - 0x24];
    s32 f0 : 1;
    s32 f1 : 1;
    s32 f2 : 1;
    s32 f3 : 1;
    s32 f4 : 1;
    s32 fpad : 27;
    u8 b84;
    u8 b85;
    u8 pad2[0x90 - 0x88];
    u32 w90;
    u32 w94;
} O;

typedef struct A {
    u8 b0;
    u8 b1;
    u8 pad[2];
    s32 w4;
    u32 w8;
    u32 wc;
} A;

typedef struct M {
    s32 id;
    A *arg;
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

extern T gNameEntryActionTransitions;

extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(O *, s32, s32, u32, u32);
extern void UiObj_ConfigureTransitions(O *, T *);
extern void UiObj_ShowTree(O *);
extern void UiObj_HideTree(O *);
extern void UiObj_Destroy(O *);
extern s32 Stub_ReturnZero(O *, u32);
extern void NameEntry_AddActionHitRects(O *);
extern void NameEntry_SetActionVisualVariant(O *, u32);
extern void NameEntry_SetActionFocus(O *, s32);
extern void NameEntry_SetActionInputBlocked(O *, u32);

static inline P *func_sel(O *o, u32 x) {
    if (o == 0) return 0;
    return UiElements_BuildFromLayout(o->sub, x, 0xe, o);
}

s32 NameEntry_HandleActionWindowMessage(O *o, M *m)
{
    A *a;
    P *p;
    T t;

    switch (m->id) {
    case 1:
        a = m->arg;
        o->w90 = 0;
        o->b84 = a->b0;
        o->b85 = 3;
        o->w94 = a->wc;
        *(u32 *)((u8 *)o + 0x8c) = 0;
        p = func_sel(o, a->w8);
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        NameEntry_AddActionHitRects(o);
        NameEntry_SetActionVisualVariant(o, a->b1);
        NameEntry_SetActionFocus(o, a->w4);
        NameEntry_SetActionInputBlocked(o, 1);
        t = gNameEntryActionTransitions;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
        if (o != 0) *(u32 *)((u8 *)o + 0x70) = 0x4e20;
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
    case 6:
        o->f3 = 1;
        if (o->f4) UiObj_Destroy(o);
        break;
    default:
        return Stub_ReturnZero(o, 0);
    }
    return 0;
}
