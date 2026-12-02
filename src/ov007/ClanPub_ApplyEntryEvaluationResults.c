#pragma opt_lifetimes off
#include "clan_pub.h"

extern void MenuWidget_InitializeEntryGroupCountdownForEvaluation(u32 entryId);
extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void MenuWidget_StoreEntryEvaluationSummary(u32 entryId, void *buf, u32 resultCode);
extern void MenuWidget_ExpireEntryGroupCountdownForEvaluation(u32 entryId, u32 resultCode);

typedef struct {
    u8 indicatorCount : 3;
    u8 firstSlotEvaluationCode : 2;
} EntryEvaluationSummaryBits;

#pragma opt_strength_reduction off
void ClanPub_ApplyEntryEvaluationResults(ClanPubWindow *clanPubWindow)
{
    s32 i;
    EntryEvaluationSummaryBits evaluationSummaryBits;
    ClanPubEntry *entry;
    MenuWidget_InitializeEntryGroupCountdownForEvaluation(clanPubWindow->entryId);
    i = 0;
    goto c1;
b1:
    entry = &clanPubWindow->entries[i];
    MI_CpuFill8(&evaluationSummaryBits, 0, 1);
    evaluationSummaryBits.indicatorCount = entry->prefix.indicatorCount;
    evaluationSummaryBits.firstSlotEvaluationCode = entry->prefix.firstSlotEvaluationCode;
    MenuWidget_StoreEntryEvaluationSummary(entry->prefix.entryId, &evaluationSummaryBits, clanPubWindow->entries[i].evaluationSummary.resultCode);
    i++;
c1:
    if (i < clanPubWindow->entryCount) goto b1;
    if (clanPubWindow->entryGroup.flags.additionalFlag) {
        i = 1;
        goto c2;
b2:
        MenuWidget_ExpireEntryGroupCountdownForEvaluation(clanPubWindow->entryGroup.entryIds[i], 3);
        i++;
c2:
        if (i < clanPubWindow->entryGroup.entryCount) goto b2;
    }
}
#pragma opt_strength_reduction reset

#pragma opt_lifetimes reset
