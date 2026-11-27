#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 entryId);
extern u16 ClanPub_GetEntryEvaluationScale(u8 *entryMetadata, u32 scaleColumn);

void ClanPub_BuildEntryEvaluationThresholds(u16 *thresholdsOut, u32 entryId)
{
    u8 *entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    s32 thresholdScalePercent = ClanPub_GetEntryEvaluationScale(entryMetadata, 2);
    thresholdsOut[0] = entryMetadata[0x1c] * thresholdScalePercent / 100;
    thresholdsOut[1] = entryMetadata[0x1d] * thresholdScalePercent / 100;
    thresholdsOut[2] = entryMetadata[0x1e] * thresholdScalePercent / 100;
    thresholdsOut[3] = entryMetadata[0x1f] * thresholdScalePercent / 100;
}
