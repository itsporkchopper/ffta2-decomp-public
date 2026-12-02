#include "battle_slot.h"
#include "battle_context.h"
#include "battle_action.h"
extern u32 Unit_IsReraiseStatusSet(u32 unit);
extern u32 Unit_GetBattleSlotProperty(u32 unit, u32 propertyId);
extern void Dir_GetDelta(s32 direction, s8 *deltaXOut, s8 *deltaYOut);
extern s32 Dir_FromDelta(s32 deltaX, s32 deltaY);
extern void Battle_RestoreTemporaryUnitPositions(void *positionOverrideWorkspace);
extern s32 Unit_CanBeDisplacedToTile(u32 unit, s32 originTileX, s32 originTileY, s32 destinationTileX, s32 destinationTileY);
extern s32 BattleScript_CallUnitDisplacementHook(void *scriptContext, u32 sourceUnit, u32 displacedUnit);
extern u8 *Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 BattleSlot_GetProperty(void *battleSlot, u32 propertyId);
extern s32 Map_AreWorldPositionsSurfaceConnected(s16 originWorldX, s16 originWorldY, s16 destinationWorldX, s16 destinationWorldY, u32 surfaceContext);
extern s32 Map_GetMovementSurfaceHeight(s16 worldX, s16 worldY, u32 surfaceContext);
extern s32 abs(s32 x);
extern u32 Map_GetMaskedTileFlags(u32 tileX, u32 tileY);
extern s16 BattleCalc_CallFunction(void *calculationContext, u32 programClassIndex, u32 functionIndex, const void *argumentFormat, u32 d, u32 e, u32 f);
extern u32 Unit_TestFlagSafe(u32 unit, u32 flagIndex);
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void MI_CpuCopy8(void *source, void *destination, u32 byteCount);
extern void Unit_SetFlag(u32 unit, u32 flagIndex, u32 enabled);
extern u32 Unit_CanTriggerEquipmentRecovery(u32 unit);
extern void Unit_RecordEquipmentRecoveryUse(u32 unit);
extern void Battle_QueueUnitTileInteractions(void *battleContext, u32 resultWorkContext, u32 unit);
extern s32 BattleScript_CallEntryFunctionWithArguments(void *entryScriptContext, u32 sourceUnit, u32 targetUnit, u32 abilityId, u32 effectValue, u32 outcomeFlags, u32 reactionAbilityId, s32 operationFunctionIndex);
extern void Battle_ApplySwappedSavedUnitPositions(void *positionOverrideWorkspace);
extern const u8 gBattleHeightChangeValueQueryArgumentFormat[];
extern const u8 gBattleHeightChangeApplyValueArgumentFormat[];

static inline BOOL nz(s32 value)
{
    switch (value) { default: return 1; case 0: return 0; }
}

s32 Battle_TryDisplaceUnitAndApplyHeightChangeEffects(BattleContext *battleContext, s32 referenceTileX, s32 referenceTileY, u16 abilityId, u32 sourceUnit, u32 displacedUnit, BattleUnitResult *unitResult, u32 resultWorkContext, u32 previewMode, u8 explicitDirection, s32 useExplicitDirection, s32 entryScriptHookDisabled, void *positionOverrideWorkspace)
{
    s32 result;
    u32 koRecoveryAvailable;
    u32 originalTileX;
    u32 originalTileY;
    u32 destinationTileYByte;
    s8 directionDeltaX;
    s8 directionDeltaY;
    s32 destinationTileX;
    s32 destinationTileY;
    s32 presentationIndex;
    BattleSlot *displacedBattleSlot;
    u32 surfaceContext;
    s16 originWorldX;
    s16 destinationWorldX;
    s16 destinationWorldY;
    s16 originWorldY;
    u32 destinationTileXByte;
    s32 heightDifference;
    u32 flag;
    s32 rr;
    s32 w;

    result = 0;
    koRecoveryAvailable = Unit_IsReraiseStatusSet(displacedUnit);
    originalTileX = (u8)Unit_GetBattleSlotProperty(displacedUnit, 0x2e);
    originalTileY = (u8)Unit_GetBattleSlotProperty(displacedUnit, 0x2f);
    if (useExplicitDirection != 0) {
        Dir_GetDelta(explicitDirection, &directionDeltaX, &directionDeltaY);
    } else {
        directionDeltaX = originalTileX - referenceTileX;
        directionDeltaY = originalTileY - referenceTileY;
        Dir_GetDelta(Dir_FromDelta(directionDeltaX, directionDeltaY), &directionDeltaX, &directionDeltaY);
    }
    destinationTileX = (s8)(u8)(originalTileX + directionDeltaX);
    destinationTileY = (s8)(u8)(originalTileY + directionDeltaY);
    Battle_RestoreTemporaryUnitPositions(positionOverrideWorkspace);
    if (Unit_CanBeDisplacedToTile(displacedUnit, (s8)originalTileX, (s8)originalTileY, destinationTileX, destinationTileY) != 0) {
        destinationTileXByte = (u8)destinationTileX;
        presentationIndex = unitResult->presentationCount - 1;
        if (presentationIndex < 0) presentationIndex = 0;
        destinationTileYByte = (u8)destinationTileY;
        unitResult->steps[4].resultTileX = destinationTileXByte;
        unitResult->steps[4].resultTileY = destinationTileYByte;
        unitResult->steps[presentationIndex].presentationFlags |= 0x400;
        if (BattleScript_CallUnitDisplacementHook((u8 *)&battleContext->calcRuntime.lawRuntime, sourceUnit, displacedUnit) != 0) {
            battleContext->battleFlags |= 8;
        }
        displacedBattleSlot = (BattleSlot *)Unit_GetProperty(displacedUnit, 1);
        surfaceContext = Unit_GetBattleSlotProperty(displacedUnit, 0x45);
        originWorldX = (s16)((BattleSlot_GetProperty(displacedBattleSlot, 0x2e) << 5) + 0x10);
        w = BattleSlot_GetProperty(displacedBattleSlot, 0x2f);
        destinationWorldX = (s16)((destinationTileX << 5) + 0x10);
        destinationWorldY = (s16)((destinationTileY << 5) + 0x10);
        originWorldY = (s16)((w << 5) + 0x10);
        if (Map_AreWorldPositionsSurfaceConnected(originWorldX, originWorldY, destinationWorldX, destinationWorldY, surfaceContext) == 0) {
            heightDifference = Map_GetMovementSurfaceHeight(destinationWorldX, destinationWorldY, surfaceContext);
            heightDifference = abs(heightDifference - Map_GetMovementSurfaceHeight(originWorldX, originWorldY, surfaceContext));
            flag = (Map_GetMaskedTileFlags(destinationTileXByte, destinationTileYByte) & 2) ? 1 : 0;
            unitResult->steps[4].values[0].valueMagnitude = BattleCalc_CallFunction((u8 *)&battleContext->calcRuntime, 4, 0x4000, gBattleHeightChangeValueQueryArgumentFormat, displacedUnit, heightDifference / 16, flag);
            if (unitResult->steps[4].values[0].valueMagnitude != 0) {
                rr = Unit_TestFlagSafe(displacedUnit, 1);
                unitResult->steps[4].presentationFlags |= 1;
                unitResult->steps[4].valueCount = 1;
                unitResult->steps[4].values[0].valueOperation = 1;
                unitResult->steps[4].values[0].valueChannel = 1;
                MI_CpuFill8(battleContext->calcRuntime.unitFlagAdditionBits, 0, 0xc);
                MI_CpuFill8(battleContext->calcRuntime.unitFlagRemovalBits, 0, 0xc);
                BattleCalc_CallFunction((u8 *)&battleContext->calcRuntime, 0, 0x4002, gBattleHeightChangeApplyValueArgumentFormat, displacedUnit, unitResult->steps[4].values[0].valueMagnitude, previewMode);
                MI_CpuCopy8(battleContext->calcRuntime.unitFlagRemovalBits, unitResult->steps[4].unitFlagRemovalBits, 0xc);
                MI_CpuCopy8(battleContext->calcRuntime.unitFlagAdditionBits, unitResult->steps[4].unitFlagAdditionBits, 0xc);
                flag = 0;
                if (rr == 0) {
                    w = Unit_TestFlagSafe(displacedUnit, 1);
                    if (w != 0) flag = 1;
                }
                if (nz(flag)) {
                    if (koRecoveryAvailable != 0) {
                        Unit_SetFlag(displacedUnit, 5, 0);
                    } else if (Unit_CanTriggerEquipmentRecovery(displacedUnit) != 0) {
                        Unit_RecordEquipmentRecoveryUse(displacedUnit);
                        koRecoveryAvailable = 1;
                    }
                    result = koRecoveryAvailable;
                }
            }
        }
        displacedBattleSlot->tileX = destinationTileXByte;
        displacedBattleSlot->tileY = destinationTileYByte;
        Battle_QueueUnitTileInteractions((u8 *)battleContext, resultWorkContext, displacedUnit);
        rr = 0;
        if (entryScriptHookDisabled == 0) {
            rr = BattleScript_CallEntryFunctionWithArguments((u8 *)&battleContext->calcRuntime.lawRuntime, sourceUnit, displacedUnit, abilityId, 0, 0x1000, 0, -1);
        }
        if (rr != 0) {
            battleContext->battleFlags |= 8;
        }
    }
    Battle_ApplySwappedSavedUnitPositions(positionOverrideWorkspace);
    return result;
}
