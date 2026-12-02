#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void MI_CpuFill8(void *, s32, s32);
extern void MI_CpuCopy8(void *, void *, s32);
extern void ClanPub_CopySlotEvaluationCodes(s32 *, u8 *, s32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void UnitActor_QueueFadeByUnit(s32, s32, s32);
extern void MenuGraphics_SetUnitStripEntryFlag(s32, s32);
extern s32 UnitActor_FindByUnit(u8 *, s32);
extern void UnitActor_Release(u8 *, s32);
extern void Unit_RemoveFromBattle(s32);
extern void Battle_GetEntrySlotFormationPosition(s32, u8 *, u8 *);
extern void Unit_PlaceInBattle(s32, u32, u32, s32);
extern s32 UnitActor_GetOrCreateDefault(u8 *, s32);
extern void UnitActor_SetVisible(s32, s32);
extern void UnitActor_SetAlpha(s32, s32);
extern void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32, u32, s32, s32);
extern void Battle_ApplyWorkingEntryAnimations(s32, s32);
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
void Battle_ReplaceWorkingEntrySlotUnits(void)
{
    u32 slotUnitReplaced[6];
    u8 slotEvaluationCodes[6];
    u8 formationTile[2];
    s32 i;
    s32 *slotUnits;
    s32 currentSlotUnit;
    s32 x3;
    s32 unitActor;
    s32 actorQueuesEmpty;
    MI_CpuFill8(slotUnitReplaced, 0, 0x18);
    ClanPub_CopySlotEvaluationCodes(Battle_GetContext()->entrySlotWorkBuffer + 6, slotEvaluationCodes, 6);
    slotUnits = Battle_GetContext()->entrySlotWorkBuffer;
    i = 0;
    goto c1;
b1: currentSlotUnit = slotUnits[i];
    if (currentSlotUnit != 0 && currentSlotUnit != *(s32 *)((u8 *)Battle_GetContext()->entrySlotWorkBuffer + i * 4 + 0x18)) {
        UnitActor_QueueFadeByUnit(currentSlotUnit, 16, 1);
        MenuGraphics_SetUnitStripEntryFlag(slotUnits[i], 0);
        slotUnitReplaced[i] = 1;
    }
    i++;
c1: if ((u32)i < 6) goto b1;
    goto c2;
b2: Battle_GetContext()->task->yield(1);
c2: if (Battle_GetContext() == 0) actorQueuesEmpty = 1; else actorQueuesEmpty = UnitActor_AreAllQueuesEmpty((u8 *)&Battle_GetContext()->actorManager);
    if (actorQueuesEmpty == 0) goto b2;
    slotUnits = Battle_GetContext()->entrySlotWorkBuffer;
    i = 0;
    goto c3;
b3: x3 = slotUnits[i];
    if (x3 != 0 && slotUnitReplaced[i] != 0) {
        x3 = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, x3);
        UnitActor_Release((u8 *)&Battle_GetContext()->actorManager, x3);
        Unit_RemoveFromBattle(slotUnits[i]);
    }
    i++;
c3: if ((u32)i < 6) goto b3;
    slotUnits = Battle_GetContext()->entrySlotWorkBuffer + 6;
    i = 0;
    goto c4;
b4: if (slotUnits[i] != 0 && (slotUnitReplaced[i] != 0 || slotUnits[i] != Battle_GetContext()->entrySlotWorkBuffer[i])) {
        Battle_GetEntrySlotFormationPosition(i, &formationTile[1], &formationTile[0]);
        Unit_PlaceInBattle(slotUnits[i], formationTile[1], formationTile[0], 0);
        unitActor = UnitActor_GetOrCreateDefault((u8 *)&Battle_GetContext()->actorManager, slotUnits[i]);
        UnitActor_SetVisible(unitActor, 1);
        UnitActor_SetAlpha(unitActor, 0);
        UnitActor_ConfigureWorkingEntryAnimationByUnit(slotUnits[i], slotEvaluationCodes[i], i == 0, 1);
    }
    i++;
c4: if ((u32)i < 6) goto b4;
    Battle_ApplyWorkingEntryAnimations(1, 1);
    i = 0;
    goto c5;
b5: UnitActor_QueueFadeByUnit(*(s32 *)((u8 *)Battle_GetContext()->entrySlotWorkBuffer + i * 4 + 0x18), 16, 0);
    i++;
c5: if ((u32)i < 6) goto b5;
    goto c6;
b6: Battle_GetContext()->task->yield(1);
c6: if (Battle_GetContext() == 0) actorQueuesEmpty = 1; else actorQueuesEmpty = UnitActor_AreAllQueuesEmpty((u8 *)&Battle_GetContext()->actorManager);
    if (actorQueuesEmpty == 0) goto b6;
    {
        BattleContext *sourceBattleContext = Battle_GetContext();
        BattleContext *destinationBattleContext = Battle_GetContext();
        MI_CpuCopy8(sourceBattleContext->entrySlotWorkBuffer + 6, destinationBattleContext->entrySlotWorkBuffer, 0x18);
    }
}
