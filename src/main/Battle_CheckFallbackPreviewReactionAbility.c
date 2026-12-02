#include "types.h"
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern s32 Battle_CalculateAbilityTargetPreview(s32 battleContext, s32 abilityId, s32 actingUnit, s32 targetUnit, u16 *previewPercentOut, u16 *previewValueOut, u8 fallbackTargetTileX, u8 fallbackTargetTileY, s32 footprintModeActive, void *effectResultBufferAddress, s32 effectResultClearCount);
extern s32 Battle_CheckPreviewReactionAbility(void *previewResults, s32 previewResultCount, s32 actingUnit, s32 reactingUnit, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, u16 abilityId, u16 *reactionAbilityIdOut);
extern s32 Ability_IsAllowedForFallbackReaction(u32 reactionAbilityId);
s32 Battle_CheckFallbackPreviewReactionAbility(s32 battleContext, s32 actingUnit, s32 targetUnit, u8 sourceTileX, u8 sourceTileY, u8 targetTileX, u8 targetTileY, u16 *reactionAbilityIdOut)
{
    u8 previewResults[0xb0];
    u16 previewPercentAndValue[2];
    s32 r;
    MI_CpuFill8(previewResults, 0, 0xb0);
    r = Battle_CalculateAbilityTargetPreview(battleContext, 0x31f, actingUnit, targetUnit, &previewPercentAndValue[1], &previewPercentAndValue[0], targetTileX, targetTileY, 0, previewResults, 4);
    r = Battle_CheckPreviewReactionAbility(previewResults, r, actingUnit, targetUnit, sourceTileX, sourceTileY, targetTileX, targetTileY, 0x31f, reactionAbilityIdOut);
    if (Ability_IsAllowedForFallbackReaction(*reactionAbilityIdOut) == 0) r = 0;
    return r;
}
