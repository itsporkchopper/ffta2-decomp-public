#include "battle_action.h"
#pragma opt_strength_reduction off

typedef struct { void *effectHandle; u16 h4; u16 hitEffectId; u16 hitSoundId; u16 ha; } ItemEffectResourceEntry;
typedef struct { s32 entryCount; ItemEffectResourceEntry entries[1]; } ItemEffectResourceList;

extern void Color_RequestZeroAddressAllocationFallback(void);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *actionResultNode);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *actionResultNode, BattleUnitResult *unitResultNode);
extern void *BattleVisual_FindItemEffectResourceEntry(u32 id, ItemEffectResourceList *resourceTable);
extern s32 BattleVisual_RequestItemEffectResource(u32 itemId, ItemEffectResourceEntry *resourceEntry);

#pragma opt_propagation off
void BattleVisual_RequestActionItemEffectResources(BattleActionResult *actionContext, ItemEffectResourceList *itemEffectResources)
{
    s32 i;
    BattleUnitResult *unitEntry;
    u32 t = actionContext->actionPresentationMode;
    if (t != 1 && t != 8 && t != 9) goto go;
    Color_RequestZeroAddressAllocationFallback();
go:
    unitEntry = Battle_GetPrimaryActionUnitList(actionContext);
    goto qcond;
qbody:
    i = 0;
    goto icond;
ibody:
    if (BattleVisual_FindItemEffectResourceEntry(*(u16 *)((u8 *)&unitEntry->steps[0].weaponId + i * 0x38), itemEffectResources) == 0) {
        if (BattleVisual_RequestItemEffectResource(*(u16 *)((u8 *)&unitEntry->steps[0].weaponId + i * 0x38), &itemEffectResources->entries[itemEffectResources->entryCount]) != 0) itemEffectResources->entryCount++;
    }
    i++;
icond:
    if (i < unitEntry->presentationCount) goto ibody;
    unitEntry = Battle_GetNextActionUnitEntry(actionContext, unitEntry);
qcond:
    if (unitEntry != 0) goto qbody;
}
