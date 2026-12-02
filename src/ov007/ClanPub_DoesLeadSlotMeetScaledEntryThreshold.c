#include "entry_data.h"
#include "clan_pub.h"

extern u32 Unit_GetProperty(u32 unit, u32 propertyId);
extern u32 ClanPub_CalculateAdjustedGrowthStage(u32 unit, u32 entryId, s32 flag);
extern float ClanPub_GetEvaluationGroupMultiplier(u32 unit, u32 entryId, s32 flag);
extern u16 ClanPub_GetEntryEvaluationScale(MenuEntryDefinition *entryMetadata, u8 *scaleColumn);

BOOL ClanPub_DoesLeadSlotMeetScaledEntryThreshold(ClanPubSlotEvaluation *leadSlotEvaluation, u32 entryId)
{
    MenuEntryDefinition *entryDefinition;
    u32 adjustedGrowthStage, y;
    entryDefinition = SystemData_GetMenuEntryDefinition(entryId);
    adjustedGrowthStage = ClanPub_CalculateAdjustedGrowthStage(leadSlotEvaluation->unit, entryId, 1);
    y = Unit_GetProperty(leadSlotEvaluation->unit, 0x10);
    ClanPub_GetEvaluationGroupMultiplier(leadSlotEvaluation->unit, entryId, 1);
    return adjustedGrowthStage + y >= (u32)((s32)entryDefinition->unk_02 * (s32)ClanPub_GetEntryEvaluationScale(entryDefinition, (u8 *)1) / 100);
}
