#include "types.h"
typedef struct { u8 pad[0xc]; void (*f)(s32); } Vt;
typedef struct { u16 h0; u8 pad[0xe]; u16 h10; u8 pad2[0xa]; u8 b1c; u8 pad3[3]; } T;
typedef struct { T t; u8 buf[0xf0]; } W;
extern void Inventory_AdjustQuantity(s32, s32);
extern void DropItemRenderer_Init(void *);
extern s32 DropItemRenderer_IsLoadFinished(void *);
extern s32 DropItemRenderer_SpawnBounceAtTile(void *, s32, s32);
extern s32 DropItemRenderer_HasInstances(void *);
extern void DropItemRenderer_Destroy(void *);
extern void MI_CpuFill8(void *, u32, u32);
extern void BattleVisual_RunMessageAndUnitSummaryList(void *, Vt *);
void BattleVisual_RequestItemIncrementAndShowDrop(u16 a, s32 b, s32 c, Vt *vt)
{
    W w;
    Inventory_AdjustQuantity(a, 1);
    DropItemRenderer_Init(w.buf);
    goto c1;
b1:
    vt->f(1);
c1:
    if (DropItemRenderer_IsLoadFinished(w.buf) == 0) goto b1;
    goto c2;
b2:
    vt->f(1);
c2:
    if (DropItemRenderer_SpawnBounceAtTile(w.buf, b, c) == 0) goto b2;
    goto c3;
b3:
    vt->f(1);
c3:
    if (DropItemRenderer_HasInstances(w.buf) != 0) goto b3;
    DropItemRenderer_Destroy(w.buf);
    MI_CpuFill8(&w.t, 0, 0x20);
    w.t.h10 = a;
    w.t.b1c = 0;
    BattleVisual_RunMessageAndUnitSummaryList(&w.t, vt);
}
