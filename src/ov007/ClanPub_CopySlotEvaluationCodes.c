#include "types.h"

typedef struct {
    u8 pad[11];
    u8 f;
} E;
extern u8 *gClanPubWindow;
extern u16 *ClanPub_GetSelectedEntry(u8 *s);
extern void ClanPub_BuildEntrySlotEvaluations(u8 *t, u32 id, u32 a, u32 b);

#pragma opt_strength_reduction off
void ClanPub_CopySlotEvaluationCodes(u32 slotValuesAddress, u8 *out, s32 n)
{
    u8 evaluationScratch[0x54];
    u8 *evaluationCodeBase;
    s32 i;
    if (gClanPubWindow == 0) {
        return;
    }
    ClanPub_BuildEntrySlotEvaluations(evaluationScratch, *ClanPub_GetSelectedEntry(gClanPubWindow), slotValuesAddress, n);
    i = 0;
    evaluationCodeBase = evaluationScratch + 11;
    goto cond;
body:
    out[i] = evaluationCodeBase[i * 12];
    i++;
cond:
    if (i < n) goto body;
}
#pragma opt_strength_reduction reset
