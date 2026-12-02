#include "entry_data.h"

extern u16 ClanPub_GetEntryEvaluationScale(MenuEntryDefinition *entryMetadata, u32 scaleColumn);

void ClanPub_BuildEntryEvaluationThresholds(u16 *thresholdsOut, u32 entryId)
{
    MenuEntryDefinition *entryMetadata = SystemData_GetMenuEntryDefinition(entryId);
    s32 thresholdScalePercent = ClanPub_GetEntryEvaluationScale(entryMetadata, 2);
    thresholdsOut[0] = entryMetadata->evaluationThresholds[0] * thresholdScalePercent / 100;
    thresholdsOut[1] = entryMetadata->evaluationThresholds[1] * thresholdScalePercent / 100;
    thresholdsOut[2] = entryMetadata->evaluationThresholds[2] * thresholdScalePercent / 100;
    thresholdsOut[3] = entryMetadata->evaluationThresholds[3] * thresholdScalePercent / 100;
}
