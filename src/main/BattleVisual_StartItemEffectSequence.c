#include "types.h"

typedef struct { u8 pad[0x10]; u8 f10; u8 f11; u16 f12_0 : 3; u16 f12_3 : 5; } ItemEffectActionAccess;
typedef struct { u8 pad[8]; u8 *preparedResources; ItemEffectActionAccess *actionContext; u8 pad2[0x10]; u16 itemId; } ItemEffectStateAccess;
typedef struct { u8 pad[0x16]; u8 pad16a : 4; u8 f16_4 : 1; } ItemEffectGateAccess;
typedef struct { u8 pad[4]; u16 f4; } UnitVisualStepAccess;
typedef struct { void *effectHandle; u8 pad[4]; u16 soundId; } ItemEffectSoundAccess;

extern u32 Battle_GetUnitBySlotIndex(u32 v);
extern void BattleVisual_GetEffectiveAbilityId(ItemEffectActionAccess *q);
extern ItemEffectGateAccess *SystemData_GetAbilityVisualEntry(void);
extern void Unit_GetTilePosition(u32 a, u8 *b, u8 *c);
extern ItemEffectSoundAccess *BattleVisual_FindItemEffectResourceEntry(u32 a, u8 *b);
extern void EfxElement_SetSceneOffsetScale(u32 v);
extern s32 ItemData_IsTypeSeventeen(u32 v);
extern void EfxPool_StartMappedSequenceWithInitialData(void *a, s32 b, u32 c, void *d, u32 e, u32 f);
extern s32 BattleVisual_ShouldOverrideItemEffectSound(u32 v);
extern void Sound_PlayBattleEffect(u32 v);
extern s32 ItemData_IsTypeFifteenOrSixteen(u32 v);
extern s32 ItemData_IsTypeTwentyFour(u32 v);

void BattleVisual_StartItemEffectSequence(ItemEffectStateAccess *visualState, u32 referenceUnitSlot, u8 unitSlot, UnitVisualStepAccess *step) {
    u8 x9, x8;
    u32 unit;
    ItemEffectGateAccess *visualDefinition;
    ItemEffectSoundAccess *itemEffectEntry;
    unit = Battle_GetUnitBySlotIndex(unitSlot);
    BattleVisual_GetEffectiveAbilityId(visualState->actionContext);
    visualDefinition = SystemData_GetAbilityVisualEntry();
    x9 = visualState->actionContext->f10;
    x8 = visualState->actionContext->f11;
    Unit_GetTilePosition(unit, &x9, &x8);
    itemEffectEntry = BattleVisual_FindItemEffectResourceEntry(visualState->itemId, visualState->preparedResources + 0xc);
    if (itemEffectEntry == 0) return;
    if (visualDefinition->f16_4 == 0) return;
    if (step->f4 & 0x2000) EfxElement_SetSceneOffsetScale(0x4000);
    else EfxElement_SetSceneOffsetScale(0x1000);
    EfxPool_StartMappedSequenceWithInitialData(itemEffectEntry->effectHandle, ItemData_IsTypeSeventeen(visualState->itemId) != 0 ? 6 : 4, referenceUnitSlot, &unitSlot, 1, 0);
    if (visualState->actionContext->f12_3 != 0) return;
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
