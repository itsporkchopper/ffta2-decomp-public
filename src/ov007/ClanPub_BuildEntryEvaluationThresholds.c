#include "types.h"

extern u8 *SystemData_GetMenuEntryDefinition(u32 id);
extern u16 ClanPub_GetEntryEvaluationScale(u8 *a, u32 b);

void ClanPub_BuildEntryEvaluationThresholds(u16 *out, u32 id)
{
    u8 *p = SystemData_GetMenuEntryDefinition(id);
    s32 m = ClanPub_GetEntryEvaluationScale(p, 2);
    out[0] = p[0x1c] * m / 100;
    out[1] = p[0x1d] * m / 100;
    out[2] = p[0x1e] * m / 100;
    out[3] = p[0x1f] * m / 100;
}
