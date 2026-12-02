#include "battle_context.h"
extern BattleContext *Battle_GetContext(void);
extern u32 ClanPub_CopyWorkingEntrySlots(void *, u32);
extern void Battle_ReplaceWorkingEntrySlotUnits(void);
s32 ScriptBuiltin_SyncWorkingEntrySlotsFromClanPub(void *vmContext, u32 functionId)
{
    u32 clanPubSlots[6];
    s32 i;
    s32 slotsDiffer = 0;
    ClanPub_CopyWorkingEntrySlots(clanPubSlots, 6);
    i = 0;
    goto cond;
body:
    if (clanPubSlots[i] != (*(u32 * *)&Battle_GetContext()->entrySlotWorkBuffer)[i]) { slotsDiffer = 1; goto out; }
    i++;
cond:
    if (i < 6) goto body;
out:
    if (slotsDiffer != 0) {
        goto wc;
wb:
        Battle_GetContext()->task->yield(1);
wc:
        if (Battle_GetContext()->spriteResourceCache.pendingLoads != 0) goto wb;
        ClanPub_CopyWorkingEntrySlots((*(u32 * *)&Battle_GetContext()->entrySlotWorkBuffer) + 6, 6);
        Battle_ReplaceWorkingEntrySlotUnits();
    }
    return 2;
}
