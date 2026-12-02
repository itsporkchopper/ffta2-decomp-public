#include "battle_action.h"

extern void MI_CpuCopy8(void *, void *, u32);
extern void Unit_ClearEquippedWeapons(void *);
extern s32 Battle_ResolveActionResults(BattleActionList *, void *, BattleActionDescriptor *, void *, u8, u8, u16, u32, u32, u32, u32, u32, u32, u32);
extern BattleActionResult *Battle_GetActionResultList(BattleActionList *);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *, BattleActionResult *);
extern void Battle_DeferSuccessorsOfMarkedUnitResults(BattleActionResult *);

s32 Battle_ResolveActionWithWeaponOverride(BattleActionList *resultListOwner, void *battleContext, BattleActionDescriptor *actionDescriptor, u8 *initiatingUnit, u8 sourceTileX, u8 sourceTileY, u16 reactionAbilityId, u32 previewMode, u32 resultWorkContext, u32 j, u32 firstTargetOverrideEnabled, u32 l, u32 effectValueScaleFx12, u32 fallbackAttackMode)
{
    u8 savedEquippedItems[10];
    s32 resolutionStatusFlags;
    BattleActionResult *resultNode;
    MI_CpuCopy8(initiatingUnit + 0x44, savedEquippedItems, 10);
    if (actionDescriptor->equippedWeaponsCleared) Unit_ClearEquippedWeapons(initiatingUnit);
    resolutionStatusFlags = Battle_ResolveActionResults(resultListOwner, battleContext, actionDescriptor, initiatingUnit, sourceTileX, sourceTileY, reactionAbilityId, previewMode, resultWorkContext, j, firstTargetOverrideEnabled, l, effectValueScaleFx12, fallbackAttackMode);
    if (actionDescriptor->equippedWeaponsCleared) MI_CpuCopy8(savedEquippedItems, initiatingUnit + 0x44, 10);
    resultNode = Battle_GetActionResultList(resultListOwner);
    if (resultNode != 0) {
        goto cond;
    body:
        resultNode = Battle_GetNextActionResultNode(resultListOwner, resultNode);
    cond:
        if (Battle_GetNextActionResultNode(resultListOwner, resultNode) != 0) goto body;
        Battle_DeferSuccessorsOfMarkedUnitResults(resultNode);
    }
    return resolutionStatusFlags;
}
