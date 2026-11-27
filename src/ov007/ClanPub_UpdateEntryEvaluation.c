#include "types.h"

typedef struct ClanPubEntrySlotAccess {
    u16 entryId;
    u8 pad2[2];
    u8 nonzeroSlotCount;
    u8 firstSlotEvaluationCode;
    u8 pad6[2];
    u32 slotUnits[6];
} ClanPubEntrySlotAccess;

extern void MI_CpuFill8(void *p, u32 v, u32 n);
extern void ClanPub_BuildEntrySlotEvaluations(u8 *r, u32 id, u32 *ptrs, u32 cnt);
extern u8 *ResourceLoad_GetEntryTemplateData(void);
extern u8 *ResourceLoad_GetEntryDataHeader(void);
extern void ClanPub_BuildEntryEvaluationSummary(u8 *out, u32 id, u8 *ent, u8 *arr, u32 cnt);

void ClanPub_UpdateEntryEvaluation(u8 *windowBytes, s32 entryIndex)
{
    s32 entryByteOffset;
    ClanPubEntrySlotAccess *entry;
    u8 *evaluation;
    u8 *t;
    u8 *q;
    if (windowBytes == 0) {
        return;
    }
    entryByteOffset = entryIndex * 0x7c;
    entry = (ClanPubEntrySlotAccess *)(windowBytes + 0xcc + entryByteOffset);
    if (entry->entryId == 0) {
        return;
    }
    evaluation = windowBytes + 0xec + entryByteOffset;
    MI_CpuFill8(evaluation, 0, 0x54);
    if (entry->nonzeroSlotCount != 0) {
        ClanPub_BuildEntrySlotEvaluations(evaluation, entry->entryId, entry->slotUnits, 6);
        entry->firstSlotEvaluationCode = evaluation[0xb];
    }
    windowBytes += 0x140;
    MI_CpuFill8(windowBytes + entryByteOffset, 0, 6);
    if (entry->nonzeroSlotCount == 0) {
        return;
    }
    t = ResourceLoad_GetEntryTemplateData();
    q = ResourceLoad_GetEntryDataHeader();
    ClanPub_BuildEntryEvaluationSummary(windowBytes + entryByteOffset, entry->entryId, evaluation, t, q != 0 ? q[1] : 0);
}
