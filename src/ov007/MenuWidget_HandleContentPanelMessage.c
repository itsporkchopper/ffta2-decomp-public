#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} O;
typedef struct A {
    u8 pad0[0x7c];
    u8 f7c;
    u8 pad1[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
} A;
typedef struct T {
    u8 pad[4];
    s16 s4;
    s16 s6;
    u16 u8;
    u16 ua;
} T;
typedef struct B {
    u16 a[8];
} B;

extern u32 func_020f86fc(void);
extern u32 func_0210649c(void);
extern u32 ClanPub_GetResource(void);
extern T *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern O *UiElement_FindById(void *a, u32 b);
extern void UiElement_SetVisibleWithChildren(O *o, u8 a);
extern u32 Graphics_AdvancePolygonId(void);
extern void func_020e6550(O *o, u32 a, u32 b);
extern void func_ov007_0213916c(A *a, u32 b, u32 c);
extern void func_ov007_021391fc(A *a);
extern void UiObj_SetRect(A *a, s32 b, s32 c, u32 d, u32 e);
extern void UiObj_ConfigureTransitions(A *a, B *b);
extern void UiObj_SetDrawPriority(A *a, u32 b);
extern void UiObj_ShowTree(A *a);
extern void UiObj_HideTree(A *a);
extern void UiElement_UpdateImagePolygonIds(O *o);
extern void UiObj_SaveRenderCounters(A *a);
extern void UiObj_RestoreRenderCounters(A *a);
extern void UiObj_Destroy(A *a);
extern u32 Stub_ReturnZero(A *a, u32 b);
extern u8 data_ov007_02142970[];
extern u16 data_ov007_0214260e[];
extern u8 data_ov007_02142784[];
extern B data_ov007_02142612;

#define G(id) UiElement_FindById((u8 *)a + 0x24, id)

#pragma opt_strength_reduction off
u32 MenuWidget_HandleContentPanelMessage(A *a, u32 *m)
{
    switch (m[0]) {
    case 1: {
        u8 *d = (u8 *)m[1];
        T *t;
        u32 r1;
        u32 i;
        B buf;
        a->f7c = 5;
        switch (data_ov007_02142970[0]) {
        case 0:
            r1 = func_020f86fc();
            break;
        case 1:
            r1 = func_0210649c();
            break;
        case 2:
            r1 = ClanPub_GetResource();
            break;
        default:
            r1 = 0;
            break;
        }
        if (a == 0) {
            t = 0;
        } else {
            t = UiElements_BuildFromLayout((u8 *)a + 0x24, r1, 10, a);
        }
        i = 0;
        goto cnd;
bdy:
        {
            u32 fl;
            O *o = G(data_ov007_0214260e[i]);
            fl = 0;
            if (data_ov007_02142784[i] == data_ov007_02142970[1]) {
                fl = 1;
            }
            UiElement_SetVisibleWithChildren(o, fl);
            if (fl != 0 && data_ov007_02142970[0] != 2) {
                func_020e6550(o, 2, Graphics_AdvancePolygonId());
            }
        }
        i++;
cnd:
        if (i < 2) goto bdy;
        G(0x52)->f = 0;
        *(u32 *)((u8 *)a + 0x80) = 0;
        func_ov007_0213916c(a, d[0], *(u16 *)(d + 2));
        func_ov007_021391fc(a);
        UiObj_SetRect(a, t->s4, t->s6, t->u8, t->ua);
        buf = data_ov007_02142612;
        UiObj_ConfigureTransitions(a, &buf);
        if (data_ov007_02142970[0] != 2) {
            UiObj_SetDrawPriority(a, 0x63);
        } else {
            UiObj_SetDrawPriority(a, 0x65);
        }
        UiObj_ShowTree(a);
        break;
    }
    case 5:
        a->b0 = 1;
        break;
    case 8:
        if (a->b1) {
            UiObj_HideTree(a);
            a->b1 = 0;
        }
        break;
    case 10:
        if (data_ov007_02142970[0] == 2) {
            UiElement_UpdateImagePolygonIds(G(0x40));
        } else {
            UiObj_SaveRenderCounters(a);
        }
        break;
    case 11:
        if (data_ov007_02142970[0] != 2) {
            UiObj_RestoreRenderCounters(a);
        }
        break;
    case 6:
        a->b3 = 1;
        if (a->b4) {
            UiObj_Destroy(a);
        }
        break;
    default:
        return Stub_ReturnZero(a, 0);
    }
    return 0;
}
#pragma opt_strength_reduction reset
