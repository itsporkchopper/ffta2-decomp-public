#include "types.h"

typedef struct O {
    u32 pad[2];
    u32 lo : 22;
    u32 f : 1;
    u32 hi : 9;
} O;
typedef struct A {
    s16 pad0[14];
    s16 x1c;
    s16 y1e;
    u16 w20;
    u16 h22;
    u8 pad1[0x24 - 0x24];
    u8 o24[0x58];
    u8 o7c_pad[0];
    u8 f7c;
    u8 pad2[3];
    s32 b0 : 1;
    s32 b1 : 1;
    s32 b2 : 1;
    s32 b3 : 1;
    s32 b4 : 1;
    s32 b5 : 1;
    u32 pad3 : 26;
    u8 o84[0x144];
    u8 f1c8;
    u8 pad4;
    u16 f1ca;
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
typedef struct R {
    s32 x, y, r, b;
} R;

extern u32 func_020f86fc(void);
extern u32 func_0210649c(void);
extern u32 ClanPub_GetResource(void);
extern T *UiElements_BuildFromLayout(void *a, u32 b, u32 c, void *d);
extern O *UiElement_FindById(void *a, u32 b);
extern void UiText_SetMessage(O *o, u32 a, u32 b);
extern void MenuWidget_SetTextRowChildVisibility(A *a, u32 b);
extern void UiObj_SetRect(A *a, s32 b, s32 c, u32 d, u32 e);
extern void HitRects_Init(void *a);
extern void HitRects_Add(void *a, R *r, u32 c);
extern void UiObj_ConfigureTransitions(A *a, B *b);
extern void UiObj_ShowTree(A *a);
extern void HitRects_Register(void *a);
extern void UiObj_HideTree(A *a);
extern void HitRects_Unregister(void *a);
extern void UiObj_Destroy(A *a);
extern u32 Stub_ReturnZero(A *a, u32 b);
extern u8 data_ov007_02142970[];
extern B data_ov007_02142622;

u32 MenuWidget_HandleTextRowMessage(A *a, u32 *m)
{
    switch (m[0]) {
    case 1: {
        u8 *d = (u8 *)m[1];
        T *t;
        u32 r1;
        R rc;
        B buf;
        a->f7c = 9;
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
            t = UiElements_BuildFromLayout((u8 *)a + 0x24, r1, 0x12, a);
        }
        *(u32 *)((u8 *)a + 0x80) = 0;
        a->f1c8 = d[0];
        a->f1ca = *(u16 *)(d + 2);
        UiText_SetMessage(UiElement_FindById((u8 *)a + 0x24, 0xa), a->f1ca, 0);
        MenuWidget_SetTextRowChildVisibility(a, *(u32 *)(d + 4));
        UiObj_SetRect(a, t->s4, (s16)(t->ua * a->f1c8 + t->s6), t->u8, t->ua);
        HitRects_Init((u8 *)a + 0x84);
        rc.x = a->x1c;
        rc.y = a->y1e + 2;
        rc.r = rc.x + a->w20;
        rc.b = rc.y + a->h22 - 4;
        HitRects_Add((u8 *)a + 0x84, &rc, 8);
        buf = data_ov007_02142622;
        UiObj_ConfigureTransitions(a, &buf);
        UiObj_ShowTree(a);
        break;
    }
    case 5:
        HitRects_Register((u8 *)a + 0x84);
        a->b0 = 1;
        break;
    case 8:
        if (a->b1) {
            UiObj_HideTree(a);
            a->b1 = 0;
        }
        break;
    case 4:
        HitRects_Unregister((u8 *)a + 0x84);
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
