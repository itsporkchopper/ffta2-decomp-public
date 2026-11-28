#pragma opt_loop_invariants off
#include "types.h"
typedef struct { u32 f0, f4, f8, fc; } D;
typedef struct { void (*cb)(u32); } Dummy;
typedef struct { u32 f0, f4, f8; void (*yieldCallback)(u32); } MapObjectHideYieldContextView;
typedef struct { u32 unit; u8 pad[0x10]; u8 f14; u8 deferredHidePending; u8 pad2[0x1a]; } MapObjectHideInteractionRecordView;
#define F0 (ents[i].unit)
#define F14 (ents[i].f14)
#define F15 (ents[i].f15)
typedef struct { u8 p[0x10]; u16 itemId; u8 pad[0xa]; u8 notificationType; u8 pad2[3]; } MapObjectItemDropNotificationView;
extern void DropItemRenderer_Init(void *);
extern u32 Efx_RequestUnitHideSequenceResource(void);
extern void Efx_WaitForHandleReadyOrAbsent(u32, MapObjectHideYieldContextView *);
extern void EfxPool_CreateInstanceFromHandle(u32);
extern s32 Unit_TestFlagSafe(u32, u32);
extern s32 Unit_TestStateFlagOne(u32);
extern void Unit_GetTilePosition(u32, u8 *, u8 *);
extern u32 Unit_GetProperty(u32, u32);
extern s32 Unit_CanTriggerEquipmentRecovery(u32);
extern void BattleVisual_RunUnitHideOrEffectSequence(u32, u32, u32, MapObjectHideYieldContextView *);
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
static inline BOOL chk(u32 unit, u32 propertyMask) { return (Unit_GetProperty(unit, 8) & propertyMask) != 0; }
s32 BattleMapObject_RunUnitHideAndItemDrops(MapObjectHideInteractionRecordView *ents, s32 count, s32 flag, MapObjectHideYieldContextView *waitContext, void **notificationHeadInOut)
{
    u32 dropRendererStorage[0xf0 / 4];
    u8 tileX;
    u8 tileY;
    u32 unitHideHandle;
    s32 deferredHidePending;
    s32 i;
    s32 off;
    s32 unitFlagTwoSet;
    s32 suppressHideMessage;
    u8 *deferredHideFlagPointer;
    DropItemRenderer_Init(dropRendererStorage);
    deferredHidePending = 0;
    unitHideHandle = Efx_RequestUnitHideSequenceResource();
    Efx_WaitForHandleReadyOrAbsent(unitHideHandle, waitContext);
    EfxPool_CreateInstanceFromHandle(unitHideHandle);
    i = deferredHidePending;
    goto cond;
body:

    unitFlagTwoSet = 0;
    if (Unit_TestFlagSafe(F0, 2) != 0) unitFlagTwoSet = 1;
    if (Unit_TestFlagSafe(F0, 2) == 0) {
        if (Unit_TestStateFlagOne(F0) == 0) goto next;
    }
    Unit_GetTilePosition(F0, &tileX, &tileY);
    if (flag == 0) {
        deferredHideFlagPointer = (u8 *)ents + 0x15 + (long)i * 0x30;
        if (*deferredHideFlagPointer == 0) goto next;
        *deferredHideFlagPointer = 0;
    } else {
        ents[(u32)i].deferredHidePending = chk(F0, 0x400) ? 1 : 0;
        deferredHideFlagPointer = &ents->deferredHidePending + (u32)i * sizeof(MapObjectHideInteractionRecordView);
        if (ents[(u32)i].f14 != 0) *deferredHideFlagPointer = 0;
        deferredHidePending |= *deferredHideFlagPointer;
    }
    if (*deferredHideFlagPointer != 0) goto next;
    suppressHideMessage = 1;
    if (F14 == 0) {
        if (Unit_CanTriggerEquipmentRecovery(F0) == 0) suppressHideMessage = 0;
    }
    BattleVisual_RunUnitHideOrEffectSequence(ents[(u32)i].unit, unitHideHandle, (unitFlagTwoSet ? 1 : 0) | (suppressHideMessage ? 0x80 : 0), waitContext);
    if (chk(ents[(u32)i].unit, 1) == 0) goto next;
    if (unitFlagTwoSet != 0 || F14 != 0) goto next;
    if (Unit_CanTriggerEquipmentRecovery(F0) != 0) goto next;
    {
        u16 dropItemId = BattleCalc_CallFunction(Battle_GetContext() + 0x6c + 0xc400, 4, 0x4007, &gBattleMapObjectUnitDropQueryArgumentFormat, F0);
        MapObjectItemDropNotificationView *dropNotification;
        if (dropItemId == 0) goto next;
        dropNotification = Mem_AllocHeap5(0x20);
        MI_CpuFill8(dropNotification, 0, 0x20);
        dropNotification->itemId = dropItemId;
        dropNotification->notificationType = 0;
        *notificationHeadInOut = List_Append(*notificationHeadInOut, dropNotification);
        Inventory_AdjustQuantity(dropItemId, 1);
        goto w1c;
w1b:
        waitContext->yieldCallback(1);
w1c:
        if (DropItemRenderer_IsLoadFinished(dropRendererStorage) == 0) goto w1b;
        goto w2c;
w2b:
        waitContext->yieldCallback(1);
w2c:
        if (DropItemRenderer_SpawnBounceAtTile(dropRendererStorage, tileX, tileY) == 0) goto w2b;
    }
next:
    i++;
cond:
    if (i < count) goto body;
    Efx_RequestHandleReleaseThunk(unitHideHandle);
    goto w3c;
w3b:
    waitContext->yieldCallback(1);
w3c:
    if (DropItemRenderer_IsLoadFinished(dropRendererStorage) == 0) goto w3b;
    goto w4c;
w4b:
    waitContext->yieldCallback(1);
w4c:
    if (DropItemRenderer_HasInstances(dropRendererStorage) != 0) goto w4b;
    DropItemRenderer_Destroy(dropRendererStorage);
    return deferredHidePending;
}
