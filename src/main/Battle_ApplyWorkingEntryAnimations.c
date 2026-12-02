#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern void ClanPub_CopySlotEvaluationCodes(s32 *, u8 *, s32);
extern s32 UnitActor_AreAllQueuesEmpty(u8 *);
extern void UnitActor_ApplyPreviewAnimationByUnit(s32, u32, s32);
extern void UnitActor_ConfigureWorkingEntryAnimationByUnit(s32, u32, s32, s32);
void Battle_ApplyWorkingEntryAnimations(s32 forceCacheCleanup, s32 usePendingSlots)
{
    u8 evaluationCodeBuffer[8];
    s32 *slotUnits;
    u8 *evaluationCodes;
    s32 i;
    s32 queuesEmpty;
    if (usePendingSlots != 0) {
        ClanPub_CopySlotEvaluationCodes(Battle_GetContext()->entrySlotWorkBuffer + 6, evaluationCodeBuffer, 6);
        slotUnits = Battle_GetContext()->entrySlotWorkBuffer + 6;
    } else {
        ClanPub_CopySlotEvaluationCodes(Battle_GetContext()->entrySlotWorkBuffer, evaluationCodeBuffer, 6);
        slotUnits = Battle_GetContext()->entrySlotWorkBuffer;
    }
    goto c1;
b1: Battle_GetContext()->task->yield(1);
c1: if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) goto b1;
    goto c2;
b2: Battle_GetContext()->task->yield(1);
c2: if (Battle_GetContext() == 0) queuesEmpty = 1; else queuesEmpty = UnitActor_AreAllQueuesEmpty((u8 *)&Battle_GetContext()->actorManager);
    if (queuesEmpty == 0) goto b2;
    evaluationCodes = evaluationCodeBuffer;
    i = 0;
    goto c4;
b4: if (slotUnits[i] != 0) {
        if (i == 0) UnitActor_ApplyPreviewAnimationByUnit(slotUnits[i], evaluationCodes[i], forceCacheCleanup);
        else UnitActor_ConfigureWorkingEntryAnimationByUnit(slotUnits[i], evaluationCodes[i], 0, forceCacheCleanup);
    }
    i++;
c4: if (i < 6) goto b4;
    goto c3;
b3: Battle_GetContext()->task->yield(1);
c3: if (Battle_GetContext() == 0) queuesEmpty = 1; else queuesEmpty = UnitActor_AreAllQueuesEmpty((u8 *)&Battle_GetContext()->actorManager);
    if (queuesEmpty == 0) goto b3;
}
