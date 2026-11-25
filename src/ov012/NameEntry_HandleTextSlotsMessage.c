#pragma opt_lifetimes off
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
    u8 b86;
    u8 b87;
    u8 pad2[0x8c - 0x88];
    s32 g0 : 1;
    s32 gpad : 31;
    u16 h90[9];
    u8 padh[0xb0 - 0xa2];
    u8 bb0;
    u8 bb1;
    u8 padb2[2];
    u8 *wb4;
    u32 wb8;
} O;

typedef struct A {
    u8 b0;
    u8 pad[3];
    s32 w4;
    u32 w8;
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

extern T data_ov012_0213752c;

extern u8 *SaveData_GetMetadata(void);
extern void func_020b18dc(void *, u32);
extern P *UiElements_BuildFromLayout(void *, u32, u32, void *);
extern void UiObj_SetRect(O *, s32, s32, u32, u32);
extern u8 *UiElement_FindById(void *, u32);
extern void UiList_ConfigureGrid(u8 *, u32, u32, u32);
extern void UiList_SetItemDrawCallback(u8 *, void *);
extern void UiList_AddGridHitRects(u8 *, u32, u32, u32);
extern void Text_Copy(void *, void *);
extern void NameEntry_WriteCharacter(O *, void *);
extern void UiObj_ConfigureTransitions(O *, T *);
extern void UiObj_ShowTree(O *);
extern void UiObj_HideTree(O *);
extern void UiObj_Destroy(O *);
extern s32 Stub_ReturnZero(O *, u32);
extern void NameEntry_PrepareTextSlotRow(void);

static inline P *func_sel(O *o, u32 x) {
    if (o == 0) return 0;
    return UiElements_BuildFromLayout(o->sub, x, 0xf, o);
}

#pragma opt_strength_reduction off
s32 NameEntry_HandleTextSlotsMessage(O *o, M *m)
{
    A *a;
    P *p;
    T t;
    u8 *src;
    s32 i;
    struct { u8 c; u8 z; } buf;

    switch (m->id) {
    case 1:
        a = m->arg;
        o->b84 = a->b0;
        o->wb8 = a->w8;
        o->b85 = 0;
        o->b87 = 0;
        *(u32 *)((u8 *)o + 0x8c) = 0;
        switch (o->b84) {
        case 0:
            o->b86 = 9;
            src = SaveData_GetMetadata() + 0x2c;
            break;
        case 1:
            o->b86 = 9;
            src = SaveData_GetMetadata() + 0x18;
            break;
        }
        if (o != 0) func_020b18dc(o->sub, 2);
        p = func_sel(o, a->w4);
        UiObj_SetRect(o, p->h4, p->h6, p->h8, p->ha);
        o->wb4 = (u8 *)((u32 *)UiElement_FindById(o->sub, 0xc))[5];
        UiList_ConfigureGrid(o->wb4, o->b86, o->b86, 0);
        UiList_SetItemDrawCallback(o->wb4, NameEntry_PrepareTextSlotRow);
        UiList_AddGridHitRects(o->wb4, o->wb8 + 0x98, 1, 4);
        i = 0;
        *(u32 *)((u8 *)o + 0x80) = 0;
        o->bb0 = 1;
        o->bb1 = 0;
        goto c1;
b1:
        Text_Copy(&o->h90[i], &o->bb0);
        i++;
c1:
        if (i < o->b86) goto b1;
        o->b85 = o->b86;
        i = 0;
        buf.z = 0;
        goto c2;
b2:
        if (*src == 0) goto d2;
        buf.c = *src;
        NameEntry_WriteCharacter(o, &buf);
        i++;
        src++;
c2:
        if (i < o->b86) goto b2;
d2:
        if (o != 0) o->g0 = 1;
        t = data_ov012_0213752c;
        UiObj_ConfigureTransitions(o, &t);
        UiObj_ShowTree(o);
        if (o != 0) *(u32 *)((u8 *)o + 0x70) = 0x4650;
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
