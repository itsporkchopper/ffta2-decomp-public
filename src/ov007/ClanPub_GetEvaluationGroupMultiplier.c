#include "types.h"

extern u32 ClanPub_ClassifyUnitEvaluationGroupMatch(u32 unit, u32 entryId);

float ClanPub_GetEvaluationGroupMultiplier(u32 unit, u32 entryId, s32 flag)
{
    float multiplier = 0.0f;
    switch (ClanPub_ClassifyUnitEvaluationGroupMatch(unit, entryId)) {
    case 0:
        multiplier = 1.0f;
        break;
    case 1:
        if (flag != 0) {
            multiplier = 1.2f;
        } else {
            multiplier = 1.1f;
        }
        break;
    case 2:
        if (flag != 0) {
            multiplier = 0.8f;
        } else {
            multiplier = 0.9f;
        }
        break;
    }
    return multiplier;
}
