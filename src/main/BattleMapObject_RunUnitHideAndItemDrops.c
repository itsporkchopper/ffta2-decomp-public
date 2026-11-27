#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } D;
typedef struct { void (*cb)(u32); } Dummy;
typedef struct { u32 f0, f4, f8; void (*fc)(u32); } DD;
typedef struct { u32 f0; u8 pad[0x10]; u8 f14; u8 f15; u8 pad2[0x1a]; } E;
#define F0 (ents[i].f0)
#define F14 (ents[i].f14)
#define F15 (ents[i].f15)
typedef struct { u8 p[0x10]; u16 f10; u8 pad[0xa]; u8 f1c; u8 pad2[3]; } N;
extern void DropItemRenderer_Init(void *);
extern u32 Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(u32, DD *);
extern void EfxPool_CreateInstanceFromHandle(u32);
extern s32 Unit_TestFlagSafe(u32, u32);
extern s32 func_020621f8(u32);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern u32 Unit_GetProperty(u32, u32);
extern s32 Unit_CanTriggerEquipmentRecovery(u32);
extern void BattleVisual_RunUnitHideOrEffectSequence(u32, u32, u32, DD *);
extern u8 *Battle_GetContext(void);
extern u32 BattleCalc_CallFunction(void *, u32, u32, void *, u32);
extern void *gBattleMapObjectUnitDropQueryArgumentFormat;
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, u32, u32);
extern void *List_Append(void *, void *);
extern void Inventory_AdjustQuantity(u32, u32);
extern s32 DropItemRenderer_IsLoadFinished(void *);
extern s32 DropItemRenderer_SpawnBounceAtTile(void *, u32, u32);
extern void Efx_RequestHandleReleaseThunk(u32);
extern s32 DropItemRenderer_HasInstances(void *);
extern void DropItemRenderer_Destroy(void *);
#pragma opt_strength_reduction off
static inline BOOL chk(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleMapObject_RunUnitHideAndItemDrops(E *ents, s32 count, s32 flag, DD *d, void **head)
{
    u32 st[0xf0 / 4];
    u8 b15;
    u8 b14;
    u32 ctx;
    s32 res;
    s32 i;
    s32 off;
    s32 r5;
    s32 r6;
    u8 *pf;
    DropItemRenderer_Init(st);
    res = 0;
    ctx = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(ctx, d);
    EfxPool_CreateInstanceFromHandle(ctx);
    i = res;
    goto cond;
body:

    r5 = 0;
    if (Unit_TestFlagSafe(F0, 2) != 0) r5 = 1;
    if (Unit_TestFlagSafe(F0, 2) == 0) {
        if (func_020621f8(F0) == 0) goto next;
    }
    Unit_GetTilePosition(F0, &b15, &b14);
    if (flag == 0) {
        pf = (u8 *)ents + 0x15 + (long)i * 0x30;
        if (*pf == 0) goto next;
        *pf = 0;
    } else {
        ents[(u32)i].f15 = chk(F0, 0x400) ? 1 : 0;
        pf = &ents->f15 + (u32)i * sizeof(E);
        if (ents[(u32)i].f14 != 0) *pf = 0;
        res |= *pf;
    }
    if (*pf != 0) goto next;
    r6 = 1;
    if (F14 == 0) {
        if (Unit_CanTriggerEquipmentRecovery(F0) == 0) r6 = 0;
    }
    BattleVisual_RunUnitHideOrEffectSequence(ents[(u32)i].f0, ctx, (r5 ? 1 : 0) | (r6 ? 0x80 : 0), d);
    if (chk(ents[(u32)i].f0, 1) == 0) goto next;
    if (r5 != 0 || F14 != 0) goto next;
    if (Unit_CanTriggerEquipmentRecovery(F0) != 0) goto next;
    {
        u16 id = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4007, &gBattleMapObjectUnitDropQueryArgumentFormat, F0);
        N *n;
        if (id == 0) goto next;
        n = Mem_AllocHeap5(0x20);
        MI_CpuFill8(n, 0, 0x20);
        n->f10 = id;
        n->f1c = 0;
        *head = List_Append(*head, n);
        Inventory_AdjustQuantity(id, 1);
        goto w1c;
w1b:
        d->fc(1);
w1c:
        if (DropItemRenderer_IsLoadFinished(st) == 0) goto w1b;
        goto w2c;
w2b:
        d->fc(1);
w2c:
        if (DropItemRenderer_SpawnBounceAtTile(st, b15, b14) == 0) goto w2b;
    }
next:
    i++;
cond:
    if (i < count) goto body;
    Efx_RequestHandleReleaseThunk(ctx);
    goto w3c;
w3b:
    d->fc(1);
w3c:
    if (DropItemRenderer_IsLoadFinished(st) == 0) goto w3b;
    goto w4c;
w4b:
    d->fc(1);
w4c:
    if (DropItemRenderer_HasInstances(st) != 0) goto w4b;
    DropItemRenderer_Destroy(st);
    return res;
}
