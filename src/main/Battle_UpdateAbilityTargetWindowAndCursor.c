#include "battle_context.h"
extern s32 Ability_HasBeyondUnitRelocationOperation(s32 abilityId);
extern void Battle_SetUnitWindowSelection(s32 unit, s32 requestUnitSelection, s32 windowIndex, void *selectionDescriptor);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 UnitActor_FindByUnit(void *actorManager, s32 unit);
extern void Unit_GetTilePosition(s32 unit, u8 *tileXOut, u8 *tileYOut);
extern s32 Battle_CheckPreviewReactionAbility(void *previewResults, s32 previewResultCount, s32 actingUnit, s32 targetUnit, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, s32 abilityId, u16 *reactionAbilityIdOut);
extern s32 Battle_CheckFallbackPreviewReactionAbility(void *battleContext, s32 actingUnit, s32 targetUnit, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, u16 *reactionAbilityIdOut);
extern void MapCursor_SetTilePosition(u8 x, u8 y);
typedef struct { u16 messageId; u16 b; u32 pad : 2; u32 optionalImagesEnabled : 1; u32 textHalfIntensity : 1; } AbilityTargetUnitWindowDescriptorView;
typedef struct { u8 targetTileY; u8 targetTileX; u16 reactionAbilityId; AbilityTargetUnitWindowDescriptorView windowSelectionDescriptor; } AbilityTargetWindowUpdateWorkspace;
void Battle_UpdateAbilityTargetWindowAndCursor(BattleContext *battleContext, s32 actingUnit, s32 targetUnit, s32 abilityId, u32 optionalUnitWindowImagesEnabled, u8 sourceTileX, u8 sourceTileY, u8 fallbackTargetTileX, u8 fallbackTargetTileY, s32 skipReactionPreview, s32 fallbackReactionPreviewEnabled, s32 footprintModeActive, void *previewResults, s32 previewResultCount)
{
    AbilityTargetWindowUpdateWorkspace targetWindowWorkspace;
    s32 t;
    s32 textHalfIntensity;
    if (targetUnit == 0 || Ability_HasBeyondUnitRelocationOperation(abilityId) != 0) {
        Battle_SetUnitWindowSelection(0, 0, 1, 0);
        return;
    }
    MI_CpuFill8(&targetWindowWorkspace.windowSelectionDescriptor, 0, 8);
    t = UnitActor_FindByUnit(&battleContext->actorManager, targetUnit);
    targetWindowWorkspace.windowSelectionDescriptor.optionalImagesEnabled = optionalUnitWindowImagesEnabled;
    if (t != 0) {
        Unit_GetTilePosition(targetUnit, &targetWindowWorkspace.targetTileX, &targetWindowWorkspace.targetTileY);
    } else {
        targetWindowWorkspace.targetTileX = fallbackTargetTileX;
        targetWindowWorkspace.targetTileY = fallbackTargetTileY;
    }
    if (skipReactionPreview == 0) {
        t = Battle_CheckPreviewReactionAbility(previewResults, previewResultCount, actingUnit, targetUnit, sourceTileX, sourceTileY, targetWindowWorkspace.targetTileX, targetWindowWorkspace.targetTileY, abilityId, &targetWindowWorkspace.reactionAbilityId);
        if (t == 0 && fallbackReactionPreviewEnabled != 0) {
            t = Battle_CheckFallbackPreviewReactionAbility(battleContext, actingUnit, targetUnit, sourceTileX, sourceTileY, targetWindowWorkspace.targetTileX, targetWindowWorkspace.targetTileY, &targetWindowWorkspace.reactionAbilityId);
        }
        if (targetWindowWorkspace.reactionAbilityId == 0) {
            targetWindowWorkspace.windowSelectionDescriptor.messageId = 0x233d;
        } else {
            targetWindowWorkspace.windowSelectionDescriptor.messageId = targetWindowWorkspace.reactionAbilityId + 0xbb8;
            if (t == 0 || footprintModeActive != 0) {
                textHalfIntensity = 1;
            } else {
                textHalfIntensity = 0;
            }
            targetWindowWorkspace.windowSelectionDescriptor.textHalfIntensity = textHalfIntensity;
        }
    }
    Battle_SetUnitWindowSelection(targetUnit, 1, 1, &targetWindowWorkspace.windowSelectionDescriptor);
    MapCursor_SetTilePosition(targetWindowWorkspace.targetTileX, targetWindowWorkspace.targetTileY);
}
