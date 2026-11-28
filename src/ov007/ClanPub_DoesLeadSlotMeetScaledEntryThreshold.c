#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern u32 Unit_GetProperty(u32 a, u32 b);
extern u32 ClanPub_CalculateAdjustedGrowthStage(u32 a, u32 id, s32 flag);
extern u32 ClanPub_GetEvaluationGroupMultiplier(u32 a, u32 id, s32 flag);
extern u16 ClanPub_GetEntryEvaluationScale(u8 *a, u8 *b);

BOOL ClanPub_DoesLeadSlotMeetScaledEntryThreshold(u32 *a, u32 id)
{
    u8 *p;
    u32 x, y;
    p = SystemData_GetMenuEntryDefinition(id);
    x = ClanPub_CalculateAdjustedGrowthStage(a[0], id, 1);
    y = Unit_GetProperty(a[0], 0x10);
    ClanPub_GetEvaluationGroupMultiplier(a[0], id, 1);
    return x + y >= (u32)((s32)p[2] * (s32)ClanPub_GetEntryEvaluationScale(p, (u8 *)1) / 100);
}
