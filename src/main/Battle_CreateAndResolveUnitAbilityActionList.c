#include "types.h"
typedef struct { u8 pad[0xc90c]; struct { u8 pad[0xc]; void (*yield)(s32); } *taskContext; u8 pad2[0xc]; u32 currentActionList; } UnitAbilityActionBattleContextPrefixView;
typedef struct {
    u8 targetTileX;
    u8 targetTileY;
    u16 f0 : 1;
    u16 f1 : 1;
    u16 pad : 13;
    u16 f15 : 1;
    u8 pad2[8];
    u32 abilityId;
    u32 abilityArgument;
    u8 pad3[0x1c - 0x14];
} UnitAbilityActionDescriptorView;
extern void MI_CpuFill8(void *, u32, u32);
extern UnitAbilityActionBattleContextPrefixView *Battle_GetContext(void);
extern u8 Unit_GetBattleSlotProperty(s32, s32);
extern u32 Battle_CreateActionList(void);
extern void Battle_SetUnitActionOrTransitionFlag(s32);
extern void Battle_ResolveActionSequence(u32, void *, void *, s32, s32, s32, s32, s32);
extern u8 *Battle_GetActionResultList(u32);
void Battle_CreateAndResolveUnitAbilityActionList(s32 actingUnit, s32 abilityId, s32 abilityArgument, u8 actionPresentationKind)
{
    UnitAbilityActionDescriptorView actionDescriptor;
    MI_CpuFill8(&actionDescriptor, 0, 0x1c);
    actionDescriptor.f0 = 0;
    actionDescriptor.targetTileX = Unit_GetBattleSlotProperty(actingUnit, 0x2e);
    actionDescriptor.targetTileY = Unit_GetBattleSlotProperty(actingUnit, 0x2f);
    actionDescriptor.abilityId = abilityId;
    actionDescriptor.abilityArgument = abilityArgument;
    actionDescriptor.f15 = 1;
    actionDescriptor.f1 = 1;
    {
        UnitAbilityActionBattleContextPrefixView *battleContext = Battle_GetContext();
        battleContext->currentActionList = Battle_CreateActionList();
    }
    Battle_SetUnitActionOrTransitionFlag(1);
    {
        UnitAbilityActionBattleContextPrefixView *actionListContext = Battle_GetContext();
        UnitAbilityActionBattleContextPrefixView *resolutionContext = Battle_GetContext();
        Battle_ResolveActionSequence(actionListContext->currentActionList, resolutionContext, &actionDescriptor, 1, actingUnit, actionDescriptor.targetTileX, actionDescriptor.targetTileY, 0);
    }
    Battle_GetActionResultList(Battle_GetContext()->currentActionList)[0x35] = actionPresentationKind;
    Battle_SetUnitActionOrTransitionFlag(0);
    Battle_GetContext()->taskContext->yield(1);
}
