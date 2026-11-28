#include "types.h"
typedef struct { u8 pad[0xc]; void (*yieldCallback)(s32); } UnitCommandWaitContextPrefixView;
typedef struct { u32 selectionCode, f4, f8, selectionArgument; } UnitCommandSelectionResultView;
typedef struct { u8 pad[0x30]; s16 worldX; u16 pad2; s16 worldZ; } UnitCommandActorPlanarPositionPrefixView;
typedef struct { u32 battleSlot, choiceControlFlags; u8 pad[8]; u32 choiceTypeIndex : 6; u32 resetChoiceState : 1; u32 flag : 1; } UnitCommandChoiceContextView;
typedef struct { u8 pad[0x10]; u32 selectionResult; u16 listedAbilityValue; u16 abilityId; u8 pad2[4]; u32 selectionArgument; u8 selectionKind; } AiQueuedCommandSelectionPrefixView;
extern u8 *Battle_GetContext(void);
extern UnitCommandActorPlanarPositionPrefixView *UnitActor_FindByUnit(void *actorManager, s32 unit);
extern void MapCursor_SetTilePosition(u8 tileX, u8 tileY);
extern void MapCursor_SetMode(s32 cursorMode);
extern u32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void Battle_RequestFirstCachedOrderUnitPreviewAndWait(u32 waitContext);
extern void Battle_SetUnitWindowSelectionFromUnit(u32 unit, s32 b);
extern void Battle_EnableCursorHeightWindow(void);
extern s32 Battle_UsesAutomaticUnitCommandInput(s32 unit);
extern void Battle_SetUnitSelectionEnabled(s32 enabled);
extern void Battle_InitializeUnitAiRuntime(s32 actingUnit, UnitCommandWaitContextPrefixView *waitContext, u32 controlFlags);
extern s32 Battle_IsUnitAiScriptWorkerPending(void);
extern void Battle_ReleaseUnitAiRuntime(void);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void BattleMenu_SetChoiceResult(void *choiceResult);
extern void BattleMenu_CreateChoiceHost(void *choiceConfiguration);
extern u32 Battle_RunUnitCommandSelection(UnitCommandChoiceContextView *choiceConfiguration, UnitCommandSelectionResultView *selectionOut, UnitCommandWaitContextPrefixView *waitContext);
u32 Battle_SelectUnitCommand(u8 *battleContext, s32 actingUnit, u32 commandSelectionFlags, UnitCommandSelectionResultView *commandSelectionOut, UnitCommandChoiceContextView *choiceContext)
{
    UnitCommandActorPlanarPositionPrefixView *unitActor = UnitActor_FindByUnit(battleContext + 0x9db8, actingUnit);
    s32 worldZ = unitActor->worldZ;
    s32 worldX = unitActor->worldX;
    AiQueuedCommandSelectionPrefixView *queuedCommand;
    MapCursor_SetTilePosition(worldX / 32, worldZ / 32);
    MapCursor_SetMode(4);
    choiceContext->battleSlot = Unit_GetProperty(actingUnit, 1);
    choiceContext->choiceControlFlags = commandSelectionFlags;
    choiceContext->flag = (commandSelectionFlags & 0x10) != 0;
    Battle_RequestFirstCachedOrderUnitPreviewAndWait(*(u32 *)(battleContext + 0xc90c));
    Battle_SetUnitWindowSelectionFromUnit(actingUnit, 0);
    Battle_EnableCursorHeightWindow();
    if (Battle_UsesAutomaticUnitCommandInput(actingUnit) != 0) {
        Battle_SetUnitSelectionEnabled(0);
        if (*(u32 *)(battleContext + 0xc92c) == 0) {
            u32 aiControlFlags = 0;
            if (commandSelectionFlags & 1) aiControlFlags |= 1;
            if (commandSelectionFlags & 2) aiControlFlags |= 2;
            aiControlFlags |= 4;
            Battle_InitializeUnitAiRuntime(actingUnit, *(UnitCommandWaitContextPrefixView **)(battleContext + 0xc90c), aiControlFlags);
            for (;;) {
                if (Battle_IsUnitAiScriptWorkerPending() == 0) break;
                (*(UnitCommandWaitContextPrefixView **)(battleContext + 0xc90c))->yieldCallback(1);
            }
            Battle_ReleaseUnitAiRuntime();
        }
        queuedCommand = *(AiQueuedCommandSelectionPrefixView **)(battleContext + 0xc92c);
        if (queuedCommand != 0) {
            UnitCommandSelectionResultView queuedSelectionResult;
            MI_CpuFill8(&queuedSelectionResult, 0, 0x10);
            switch (queuedCommand->selectionResult) {
            case 0:
                queuedSelectionResult.selectionCode = 0x10000004;
                *commandSelectionOut = queuedSelectionResult;
                BattleMenu_SetChoiceResult(&queuedSelectionResult);
            break;
            case 0x80000000:
                queuedSelectionResult.selectionCode = queuedCommand->abilityId;
                queuedSelectionResult.f4 = queuedCommand->listedAbilityValue;
                *(u8 *)&queuedSelectionResult.f8 = queuedCommand->selectionKind;
                queuedSelectionResult.selectionArgument = queuedCommand->selectionArgument;
                *commandSelectionOut = queuedSelectionResult;
                BattleMenu_SetChoiceResult(&queuedSelectionResult);
            }
        return queuedCommand->selectionResult;
        }
    } else {
        Battle_SetUnitSelectionEnabled((commandSelectionFlags & 8) != 0);
        *(u32 *)(Battle_GetContext() + 0xc930) &= ~1;
        BattleMenu_CreateChoiceHost(choiceContext);
        switch (Battle_RunUnitCommandSelection(choiceContext, commandSelectionOut, *(UnitCommandWaitContextPrefixView **)(battleContext + 0xc90c)) - 0x10000001) {
        case 4:
            Battle_SetUnitWindowSelectionFromUnit(0, 0);
            return commandSelectionOut->f4 | 0x8000000;
        case 5:
            Battle_SetUnitWindowSelectionFromUnit(0, 0);
            return 0x10000000;
        case 1:
            Battle_SetUnitSelectionEnabled(1);
            *(u32 *)(battleContext + 0xc930) |= 0x10;
        case 0:
            return 0x20000000;
        case 2:
            return 0x40000000;
        case 3:
            return 0;
        case 6:
            return 0x4000000;
        default:
            return 0x80000000;
        }
    }
    return 0;
}
