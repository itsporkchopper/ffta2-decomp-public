#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_loop_invariants off

typedef struct T { u8 pad[0xc]; void (*f0c)(u32); } T;
typedef struct A {
    u8 b0; u8 p1[3]; u32 w[5]; u8 pad[0x3f0]; u16 h[5]; u8 pad2[0xfe];
} A;
typedef struct B {
    u32 f0; u32 f4; u32 f8; u32 fc; u32 f10; u16 h14; u16 h16; u8 pad18[2];
    u8 b1a; u8 b1b; u8 b1c; u8 pad1d[3]; u32 f20; u32 f24; u8 pad28[0x10];
    u8 b38; u8 pad39[0x13];
} B;
typedef struct F { u32 lo : 12; s32 f : 1; u32 rest : 19; } F;
typedef struct P { u8 pad[0x11]; u8 f11; } P;
typedef struct Q { u32 w[3]; u16 h10; u16 h12; } Q;

extern P *SaveData_GetSceneLoadParameters(void);
extern F *SaveData_GetSecondaryBlockThunk(void);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u32 UiTextPanel_GetMinimumGroupY(s32);
extern u32 Msg_GetString(u32 a, u32 b, u32 c);
extern u32 Obj_CreateListWindow(B *b, A *a);
extern void Obj_SetCurrentById(u32 h);
extern void Obj_RequestOpenById(u32 h);
extern void Obj_DisableChoiceById(u32 h, u32 f);
extern s32 func_0201d61c(void);
extern s32 func_0201d62c(void);
extern s32 Inventory_CountOwnedEquipmentEntries(void);
extern s32 Inventory_CountOwnedCategorySevenEntries(void);
extern void UiWindow_GetOrCreateNumericWindow(u32 z, Q *q);
extern u32 Obj_GetStateById(u32 h);
extern void UiWindow_RequestDefaultNumericWindowClose(void);
extern void Obj_RequestCloseById(u32 h);
extern s32 Obj_GetSelectedItemById(u32 h);
extern void Obj_DestroyById(u32 *h);

s32 Obj_RunSceneMenuChoiceList(T *t, u16 b)
{
    P *p;
    B bb;
    A a;
    Q q;
    u32 h;
    s32 r;
    u8 n;
    s32 i;

    p = SaveData_GetSceneLoadParameters();
    r = -1;
    MI_CpuFill8(&bb, 0, 0x4c);
    bb.f20 = 0;
    bb.f24 = 0;
    MI_CpuFill8(&a, 0, 0x510);
    bb.f4 = 1;
    bb.f8 = 1;
    bb.fc = 3;
    bb.h14 = 0;
    bb.h16 = UiTextPanel_GetMinimumGroupY(0) - 0xd4;
    a.w[0] = Msg_GetString(0x23c4, 0, 0);
    a.h[0] = 0;
    a.w[1] = Msg_GetString(0x2399, 0, 0);
    a.h[1] = 1;
    a.w[2] = Msg_GetString((u16)(p->f11 != 0 ? 0x23c7 : 0x239a), 0, 0);
    a.h[2] = 2;
    a.w[3] = Msg_GetString(0x2348, 0, 0);
    a.h[3] = 3;
    a.w[4] = Msg_GetString(0x23d4, 0, 0);
    a.h[4] = 4;
    n = 5;
    a.b0 = n;
    bb.b1a = n;
    bb.b1b = 0;
    bb.b1c = 0;
    bb.f20 = 7;
    bb.b38 = 0x48;
    i = 0;
    goto cond;
body:
    if (b == a.h[i]) {
        bb.b1b = i;
        goto out;
    }
    i++;
cond:
    if (i < a.b0) goto body;
out:
    h = Obj_CreateListWindow(&bb, &a);
    Obj_SetCurrentById(h);
    Obj_RequestOpenById(h);
    if (SaveData_GetSecondaryBlockThunk()->f == 0) Obj_DisableChoiceById(h, 0);
    if (func_0201d61c() != 0) Obj_DisableChoiceById(h, 1);
    if (func_0201d62c() != 0) Obj_DisableChoiceById(h, 1);
    if (func_0201d61c() != 0) Obj_DisableChoiceById(h, 2);
    if (Inventory_CountOwnedEquipmentEntries() + Inventory_CountOwnedCategorySevenEntries() == 0) Obj_DisableChoiceById(h, 4);
    MI_CpuFill8(&q, 0, 0x10);
    q.w[2] = 0;
    q.h10 = 0xfff;
    q.h12 = 0xfff;
    UiWindow_GetOrCreateNumericWindow(0, &q);
    for (;;) {
        switch (Obj_GetStateById(h)) {
        case 7:
            UiWindow_RequestDefaultNumericWindowClose();
            Obj_RequestCloseById(h);
            r = Obj_GetSelectedItemById(h);
            break;
        case 9:
            r = -1;
            UiWindow_RequestDefaultNumericWindowClose();
            Obj_RequestCloseById(h);
            break;
        case 5:
            Obj_DestroyById(&h);
            break;
        case 6:
            return r;
        }
        t->f0c(1);
    }
}
