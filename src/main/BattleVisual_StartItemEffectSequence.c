#include "ability_data.h"
#include "battle_action.h"

typedef struct { u8 pad[8]; u8 *preparedResources; BattleActionResult *actionContext; u8 pad2[0x10]; u16 itemId; } ItemEffectStateAccess;
typedef struct { void *effectHandle; u8 pad[4]; u16 soundId; } ItemEffectSoundAccess;

extern u32 Battle_GetUnitBySlotIndex(u32 slotNumber);
extern u32 BattleVisual_GetEffectiveAbilityId(BattleActionResult *actionContext);
extern void Unit_GetTilePosition(u32 unit, u8 *tileXOut, u8 *tileYOut);
extern ItemEffectSoundAccess *BattleVisual_FindItemEffectResourceEntry(u32 a, u8 *resourceTable);
extern void EfxElement_SetSceneOffsetScale(u32 offsetScaleFx12);
extern s32 ItemData_IsTypeSeventeen(u32 itemId);
extern void EfxPool_StartMappedSequenceWithInitialData(void *handle, s32 sequenceMapIndex, u32 primaryBattleSlot, void *initialData, u32 initialDataByteCount, u32 spriteTextureXFlipEnabled);
extern s32 BattleVisual_ShouldOverrideItemEffectSound(u32 itemId);
extern void Sound_PlayBattleEffect(u32 soundId);
extern s32 ItemData_IsTypeFifteenOrSixteen(u32 itemId);
extern s32 ItemData_IsTypeTwentyFour(u32 itemId);

void BattleVisual_StartItemEffectSequence(ItemEffectStateAccess *visualState, u32 referenceUnitSlot, u8 unitSlot, BattleUnitResultStep *step) {
    u8 tileX, tileY;
    u32 unit;
    AbilityVisualEntry *visualDefinition;
    ItemEffectSoundAccess *itemEffectEntry;
    unit = Battle_GetUnitBySlotIndex(unitSlot);
    visualDefinition = SystemData_GetAbilityVisualEntry(BattleVisual_GetEffectiveAbilityId(visualState->actionContext));
    tileX = visualState->actionContext->descriptor.targetTileX;
    tileY = visualState->actionContext->descriptor.targetTileY;
    Unit_GetTilePosition(unit, &tileX, &tileY);
    itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualState->itemId, visualState->preparedResources + 0xc);
    if (itemEffectEntry == 0) return;
    if (visualDefinition->hasItemEffect == 0) return;
    if (step->presentationFlags & 0x2000) EfxElement_SetSceneOffsetScale(0x4000);
    else EfxElement_SetSceneOffsetScale(0x1000);
    EfxPool_StartMappedSequenceWithInitialData(itemEffectEntry->effectHandle, ItemData_IsTypeSeventeen(visualState->itemId) != 0 ? 6 : 4, referenceUnitSlot, &unitSlot, 1, 0);
    if (visualState->actionContext->descriptor.commandId != 0) return;
    if (BattleVisual_ShouldOverrideItemEffectSound(visualState->itemId) == 0) {
        Sound_PlayBattleEffect(itemEffectEntry->soundId);
        return;
    }
    if (ItemData_IsTypeFifteenOrSixteen(visualState->itemId) != 0) {
        Sound_PlayBattleEffect(0x22);
        return;
    }
    if (ItemData_IsTypeTwentyFour(visualState->itemId) == 0) return;
    Sound_PlayBattleEffect(0x12);
}
