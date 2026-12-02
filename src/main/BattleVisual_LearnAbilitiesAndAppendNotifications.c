#include "battle_action.h"

typedef struct { u8 pad[0x10]; u32 unit; u16 learnedAbilityId; u16 h16; u8 pad2[4]; u8 b1c; } LearnedAbilityNotificationView;

extern BattleActionResult *Battle_GetActionResultList(BattleActionList *resultListOwner);
extern BattleActionResult *Battle_GetNextActionResultNode(BattleActionList *resultListOwner, BattleActionResult *n);
extern BattleUnitResult *Battle_GetPrimaryActionUnitList(BattleActionResult *n);
extern BattleUnitResult *Battle_GetNextActionUnitEntry(BattleActionResult *n, BattleUnitResult *unitResultNode);
extern s32 BattleResult_PassesAbilityLearningStepGate(BattleUnitResult *q);
extern u16 Ability_GetLearnedAbilityId(u32 abilityId);
extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern s32 Unit_TestKoStatus(u32 unit);
extern s32 Unit_TestFlag(u32 unit, u32 k);
extern s32 Unit_HasLearnedAbility(u32 unit, u32 abilityId);
extern void Unit_LearnAbilityByTypeSearch(u32 unit, u32 abilityId);
extern LearnedAbilityNotificationView *Mem_AllocHeap5(u32 signedSize);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void *List_Append(void *a, void *node);

void BattleVisual_LearnAbilitiesAndAppendNotifications(BattleActionList *resultListOwner)
{
    BattleActionResult *actionResultNode;
    BattleUnitResult *unitEntry;
    u16 learnedAbilityId;
    LearnedAbilityNotificationView *notificationRecord;
    actionResultNode = Battle_GetActionResultList(resultListOwner);
    goto ncond;
nbody:
    if (actionResultNode->descriptor.commandId == 0) {
        learnedAbilityId = Ability_GetLearnedAbilityId((u16)actionResultNode->descriptor.abilityId);
        if (learnedAbilityId != 0) {
            unitEntry = Battle_GetPrimaryActionUnitList(actionResultNode);
            goto qcond;
qbody:
            if (BattleResult_PassesAbilityLearningStepGate(unitEntry) != 0
                && (u16)Unit_GetProperty(unitEntry->unit, 0x29) == 0x360
                && Unit_TestKoStatus(unitEntry->unit) == 0
                && Unit_TestFlag(unitEntry->unit, 9) == 0
                && Unit_HasLearnedAbility(unitEntry->unit, learnedAbilityId) == 0) {
                Unit_LearnAbilityByTypeSearch(unitEntry->unit, learnedAbilityId);
                notificationRecord = Mem_AllocHeap5(0x20);
                MI_CpuFill8(notificationRecord, 0, 0x20);
                notificationRecord->unit = unitEntry->unit;
                notificationRecord->learnedAbilityId = learnedAbilityId;
                notificationRecord->h16 = 0xb;
                notificationRecord->b1c = 8;
                resultListOwner->notifications = List_Append(resultListOwner->notifications, notificationRecord);
            }
            unitEntry = Battle_GetNextActionUnitEntry(actionResultNode, unitEntry);
qcond:
            if (unitEntry != 0) goto qbody;
        }
    }
    actionResultNode = Battle_GetNextActionResultNode(resultListOwner, actionResultNode);
ncond:
    if (actionResultNode != 0) goto nbody;
}
