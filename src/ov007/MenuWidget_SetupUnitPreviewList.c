#include "types.h"
typedef struct {
    u8 pad[0x7c];
    u8 *p7c;
} Q;
typedef struct {
    u8 pad[0x10];
    u16 f10;
    u16 f12;
    Q *p14;
} P;
typedef struct {
    u8 pad[8];
    u32 f8;
    u8 pad2[0x14];
} Ee;
typedef struct {
    u8 pad[0x88];
    u16 f88;
    u8 pad2[0x309 - 0x8a];
    u8 f309;
    u8 pad3[0x30c - 0x30a];
    s16 f30c;
    s16 f30e;
    u16 f310;
    u16 f312;
    Ee f314[4];
    u32 f394[4];
    u8 pad4[0x3f0 - 0x3a4];
    Q *p3f0;
    u8 pad5[0x3f7 - 0x3f4];
    u8 f3f7;
    u8 pad6[0x404 - 0x3f8];
    u32 f404;
} S;
extern P *UiElement_FindById(void *a, u32 b);
extern u32 UiList_GetVisibleRowCount(Q *q);
extern void UiList_SetVisibleRowCount(Q *q);
extern void func_020b18dc(void *a, u32 b);
extern void UiList_SetItemDrawCallback(Q *q, void *cb);
extern void Map_GetViewPosition(void *a, void *b);
extern u8 func_ov007_0213e440(u32 a, void *b, u32 c);
extern void MI_CpuFill8(void *a, u32 b, u32 c);
extern u32 func_020e5260(u32 a, u32 b);
extern u32 UnitActor_GetRenderInstanceByUnit(u32 a);
extern void func_02040720(u32 a, u32 b);
extern u32 func_ov007_0213a70c(void);

#pragma opt_strength_reduction off
void MenuWidget_SetupUnitPreviewList(S *a) {
    u8 *t;
    s32 i;
    P *p;
    u32 r;
    u32 v;
    p = UiElement_FindById((u8 *)a + 0x24, 0x6e);
    a->p3f0 = p->p14;
    a->f310 = p->f10;
    a->f312 = p->f12;
    if (a->f3f7 == 0) {
        a->f3f7 = UiList_GetVisibleRowCount(a->p3f0);
        *(u16 *)((u8 *)a->p3f0 + 0x98) = 0;
        UiList_SetVisibleRowCount(a->p3f0);
    }
    t = a->p3f0 ? a->p3f0->p7c : 0;
    if (t != 0) {
        func_020b18dc(t + 0x24, 0x3e);
    }
    UiList_SetItemDrawCallback(a->p3f0, func_ov007_0213a70c);
    Map_GetViewPosition(&a->f30c, &a->f30e);
    a->f309 = func_ov007_0213e440(a->f88, a->f314, 4);
    MI_CpuFill8(a->f394, 0, 0x10);
    i = 0;
    goto cond;
body:
    if ((v = a->f314[i].f8) != 0) {
        r = func_020e5260(a->f404, v);
        a->f394[i] = r;
        if (r != 0) {
            r = UnitActor_GetRenderInstanceByUnit(r);
            if (r != 0) {
                func_02040720(r, 0);
            }
        }
    }
    i++;
cond:
    if (i < a->f309) goto body;
}
#pragma opt_strength_reduction reset
