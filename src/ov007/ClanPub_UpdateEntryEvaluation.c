#include "clan_pub.h"

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_BuildEntrySlotEvaluations(ClanPubEntryEvaluation *evaluation, u32 entryId, u32 *ptrs, u32 cnt);
extern u8 *ResourceLoad_GetEntryTemplateData(void);
extern u8 *ResourceLoad_GetEntryDataHeader(void);
extern void ClanPub_BuildEntryEvaluationSummary(ClanPubEntryEvaluationSummary *out, u32 entryId, ClanPubEntryEvaluation *ent, u8 *arr, u32 cnt);

void ClanPub_UpdateEntryEvaluation(ClanPubWindow *window, s32 entryIndex)
{
    s32 entryByteOffset;
    ClanPubEntryPrefix *entry;
    ClanPubEntryEvaluation *evaluation;
    u8 *entryTemplateData;
    u8 *entryDataHeader;
    if (window == 0) {
        return;
    }
    entryByteOffset = entryIndex * sizeof(ClanPubEntry);
    entry = (ClanPubEntryPrefix *)((u8 *)&window->entries[0].prefix + entryByteOffset);
    if (entry->entryId == 0) {
        return;
    }
    evaluation = (ClanPubEntryEvaluation *)((u8 *)&window->entries[0].evaluation + entryByteOffset);
    MI_CpuFill8(evaluation, 0, sizeof(ClanPubEntryEvaluation));
    if (entry->nonzeroSlotCount != 0) {
        ClanPub_BuildEntrySlotEvaluations(evaluation, entry->entryId, entry->slotUnits, CLAN_PUB_SLOT_COUNT);
        entry->firstSlotEvaluationCode = evaluation->slots[0].evaluationCode;
    }
    MI_CpuFill8((u8 *)&window->entries[0].evaluationSummary + entryByteOffset, 0, sizeof(ClanPubEntryEvaluationSummary));
    if (entry->nonzeroSlotCount == 0) {
        return;
    }
    entryTemplateData = ResourceLoad_GetEntryTemplateData();
    entryDataHeader = ResourceLoad_GetEntryDataHeader();
    ClanPub_BuildEntryEvaluationSummary((ClanPubEntryEvaluationSummary *)((u8 *)&window->entries[0].evaluationSummary + entryByteOffset), entry->entryId, evaluation, entryTemplateData, entryDataHeader != 0 ? entryDataHeader[1] : 0);
}
