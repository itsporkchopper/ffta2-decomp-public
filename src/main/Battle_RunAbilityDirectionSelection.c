#include "types.h"
#pragma opt_loop_invariants off
#pragma opt_strength_reduction off

extern u8 *AbilityData_GetRecord(u32 a);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern u8 *UnitActor_FindByUnit(u8 *actorManager, u32 unit);
extern u8 Unit_GetDirection(u32 a);
extern void UnitActor_GetAnimationId(u8 *a);
extern u8 MapCursor_GetMode(void);
extern void BattleVisual_LoadDirectionCursorFrame(void *frameRuntimeOut, u32 waitTask);
extern u32 Unit_UsesFixedSpriteFacing(u32 a);
extern void MapCursor_SetModeForAbility(u32 inputPolicyUnit, u32 abilityId, u32 requestedMode);
extern u32 Unit_GetNthWeapon(u32 a, u32 b);
extern u32 Battle_RefreshAbilityTargetHighlights(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, s32 g, s32 h, u32 i);
extern u32 Battle_UsesAutomaticUnitCommandInput(u32 a);
extern void Task_WaitForInputOrTimeout(u32 a, u32 b, u32 c, u32 d, u32 e);
extern void UiTextPanel_Show(u32 a, u32 b, u32 c, u32 d);
extern u32 Dir_FromDelta(s32 a, s32 b);
extern u32 Pad_GetPressed(void);
extern u32 Battle_ApplyDirectionTouchInput(u32 fallbackInputMask, u8 *unitActor, u8 *requestedDirectionOut, u8 *touchAnchorDirectionInOut);
extern u32 *SaveData_GetMenuOptionFlags(void);
extern void Sound_PlayMenuEffect(u32 a);
extern void UnitActor_QueueTurnByUnit(u32 a, u32 b, u32 c);
extern void UiTextPanel_HideGroup(u32 a);
extern u32 Battle_TestAbilityTargetArea(u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u32 g, u32 h, u32 i, u32 j, u32 k, u32 *l);
extern u32 Battle_RunAbilityTargetSelectionByType(u32 a, u8 *b, u32 c, u8 *d, u32 *e, u32 s, u32 f, u32 g, u32 h, u32 i, u32 j, u32 l, u32 k);
extern void Map_ClearAllTileHighlightCodes(void);
extern void Map_SetTileHighlightDrawingEnabled(u32 a);
extern void SpriteFrame_FreeRuntimeAndClear(void *frameRuntimeStorage);

typedef struct { s8 x; s8 y; } AbilityDirectionTileOffset;
typedef struct { AbilityDirectionTileOffset byDirection[4]; } AbilityDirectionTileOffsetTable;
extern const AbilityDirectionTileOffsetTable gBattleAbilityDirectionTileOffsets;

typedef struct { u32 frameRuntime; s16 screenX; s16 screenY; s16 projectedDepth; u8 selectedDirection; u8 pad; u32 w; } AbilityDirectionCursorStateView;
typedef struct { u8 pad[0x30]; s16 worldX; s16 pad32; s16 worldZ; u8 pad36[6]; u16 projectedX; u16 projectedY; u16 projectedDepth; } AbilityDirectionActorPositionView;
typedef struct { u8 pad[0x18]; u8 targetTileX; u8 targetTileY; } QueuedAbilityTargetTileView;
typedef struct { u32 p[3]; void (*yield)(u32); } AbilityDirectionTaskYieldView;
typedef struct { u32 b0 : 1; } Fl;
typedef struct { u8 pad[0xb]; u8 b0b; } CB;

#define PX (p->worldX / 32)
#define PY (p->worldZ / 32)

u32 Battle_RunAbilityDirectionSelection(u32 targetSelectionOut, u8 *battleContext, u32 actingUnit, u32 *abilitySelection, u32 choiceConfiguration, u32 f8, u32 inputPolicyUnit)
{
    AbilityDirectionCursorStateView directionCursor;
    AbilityDirectionTileOffsetTable directionOffsets;
    u32 targetTileEmpty;
    u8 requestedDirection;
    u8 touchAnchorDirection;
    u32 choiceConfigurationAddress;
    u8 initialDirection;
    u8 savedCursorMode;
    u32 touchInputMask;
    AbilityDirectionActorPositionView *p;
    u32 r6;
    u32 primaryWeaponId;
    u32 automaticDirection;
    u32 directionOffsetIndex;

    directionOffsets = gBattleAbilityDirectionTileOffsets;
    switch (((CB *)AbilityData_GetRecord((u16)*abilitySelection))->b0b) {
    case 0x10:
    case 0x11:
        directionOffsetIndex = 0;
        goto lc;
    lb:
        directionOffsets.byDirection[directionOffsetIndex].x *= 2;
        directionOffsets.byDirection[directionOffsetIndex].y *= 2;
        directionOffsetIndex++;
    lc:
        if (directionOffsetIndex < 4) goto lb;
    }
    MI_CpuFill8(&directionCursor, 0, 0x10);
    p = (AbilityDirectionActorPositionView *)UnitActor_FindByUnit(battleContext + 0x1b8 + 0x9c00, actingUnit);
    initialDirection = Unit_GetDirection(actingUnit);
    UnitActor_GetAnimationId((u8 *)p);
    savedCursorMode = MapCursor_GetMode();
    BattleVisual_LoadDirectionCursorFrame(&directionCursor, *(u32 *)(battleContext + 0xc000 + 0x90c));
    if (Unit_UsesFixedSpriteFacing(actingUnit) == 0) *(AbilityDirectionCursorStateView **)(battleContext + 0xc000 + 0x920) = &directionCursor;
    {
        u16 projectedXBits = p->projectedX;
        u16 projectedYBits = p->projectedY;
        directionCursor.screenY = projectedYBits;
        directionCursor.screenX = projectedXBits;
    }
    directionCursor.projectedDepth = p->projectedDepth;
    directionCursor.screenY -= 0x20;
    directionCursor.selectedDirection = initialDirection;
    requestedDirection = initialDirection;
    touchAnchorDirection = initialDirection;
    MapCursor_SetModeForAbility(inputPolicyUnit, (u16)*abilitySelection, 0);
    primaryWeaponId = f8 ? 0 : Unit_GetNthWeapon(actingUnit, 0);
    if (Battle_RefreshAbilityTargetHighlights((u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (s8)(directionOffsets.byDirection[initialDirection].x + PX), (s8)(directionOffsets.byDirection[initialDirection].y + PY), 1) == 0) return 0;
    if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
        Task_WaitForInputOrTimeout(*(u32 *)(battleContext + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
    } else {
        UiTextPanel_Show(0, 3, 0x23de, 0);
        (*(AbilityDirectionTaskYieldView **)(battleContext + 0xc000 + 0x90c))->yield(1);
    }
    choiceConfigurationAddress = choiceConfiguration;
    for (;;) {
        if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) {
            r6 = 0;
            automaticDirection = Dir_FromDelta((s8)((*(QueuedAbilityTargetTileView **)(battleContext + 0xc000 + 0x92c))->targetTileX - PX), (s8)((*(QueuedAbilityTargetTileView **)(battleContext + 0xc000 + 0x92c))->targetTileY - PY));
            if (automaticDirection != requestedDirection) requestedDirection = automaticDirection;
            else r6 = 1;
        } else {
            r6 = Pad_GetPressed();
            if ((r6 & 0xf0) == 0) touchInputMask = Battle_ApplyDirectionTouchInput(0, (u8 *)p, &requestedDirection, &touchAnchorDirection);
            if (touchInputMask != 0) {
                r6 = touchInputMask;
                goto norm;
            }
            if (((Fl *)SaveData_GetMenuOptionFlags())->b0 == 0) {
norm:
                if (r6 & 0x20) requestedDirection = 1;
                else if (r6 & 0x10) requestedDirection = 2;
                else if (r6 & 0x40) requestedDirection = 3;
                else if (r6 & 0x80) requestedDirection = 0;
            } else {
                if (r6 & 0x20) requestedDirection = 0;
                else if (r6 & 0x10) requestedDirection = 3;
                else if (r6 & 0x40) requestedDirection = 1;
                else if (r6 & 0x80) requestedDirection = 2;
            }
        }
        if (directionCursor.selectedDirection != requestedDirection) {
            touchAnchorDirection = 0xff;
            directionCursor.selectedDirection = requestedDirection;
            Sound_PlayMenuEffect(6);
            UnitActor_QueueTurnByUnit(actingUnit, directionCursor.selectedDirection, 0);
            primaryWeaponId = f8 ? 0 : Unit_GetNthWeapon(actingUnit, 0);
            Battle_RefreshAbilityTargetHighlights((u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1);
            if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) Task_WaitForInputOrTimeout(*(u32 *)(battleContext + 0xc000 + 0x90c), 8, 1, 0xa9, 0);
        } else if (r6 & 2) {
            Sound_PlayMenuEffect(4);
            UnitActor_QueueTurnByUnit(actingUnit, initialDirection, 0);
            UiTextPanel_HideGroup(0);
            r6 = 0;
            goto out;
        } else if (r6 & 1) {
            primaryWeaponId = f8 ? 0 : Unit_GetNthWeapon(actingUnit, 0);
            r6 = Battle_TestAbilityTargetArea((u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1, 0, f8, &targetTileEmpty);
            if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) != 0) r6 = 1;
            if (r6 == 0) {
                Sound_PlayMenuEffect(10);
            } else {
                UiTextPanel_HideGroup(0);
                Sound_PlayMenuEffect(1);
                *(u32 *)(battleContext + 0xc000 + 0x920) = 0;
                r6 = Battle_RunAbilityTargetSelectionByType(targetSelectionOut, battleContext, actingUnit, (u8 *)p, abilitySelection, choiceConfigurationAddress, (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (u8)(s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1, f8, targetTileEmpty, 0, inputPolicyUnit);
                if (r6 != 0) goto out;
                if (Unit_UsesFixedSpriteFacing(actingUnit) == 0) *(AbilityDirectionCursorStateView **)(battleContext + 0xc000 + 0x920) = &directionCursor;
                primaryWeaponId = f8 ? 0 : Unit_GetNthWeapon(actingUnit, 0);
                Battle_RefreshAbilityTargetHighlights((u32)battleContext, actingUnit, primaryWeaponId, (u16)*abilitySelection, (u8)PX, (u8)PY, (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].x + PX), (s8)(directionOffsets.byDirection[directionCursor.selectedDirection].y + PY), 1);
                if (Battle_UsesAutomaticUnitCommandInput(inputPolicyUnit) == 0) UiTextPanel_Show(0, 3, 0x23de, 0);
            }
        }
        (*(AbilityDirectionTaskYieldView **)(battleContext + 0xc000 + 0x90c))->yield(1);
    }
out:
    Map_ClearAllTileHighlightCodes();
    Map_SetTileHighlightDrawingEnabled(0);
    *(u32 *)(battleContext + 0xc000 + 0x920) = 0;
    SpriteFrame_FreeRuntimeAndClear(&directionCursor);
    MapCursor_SetModeForAbility(inputPolicyUnit, (u16)*abilitySelection, savedCursorMode);
    return r6;
}
