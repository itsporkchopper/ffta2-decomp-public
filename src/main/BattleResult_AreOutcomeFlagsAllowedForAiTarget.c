#include "types.h"
s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(u32 outcomeFlags)
{
    u32 m = outcomeFlags & 7;
    if (m == 1 || (outcomeFlags & 0x40) || (outcomeFlags & 0x400)) return 0;
    if (m == 0) {
        if (outcomeFlags & 8) return 0;
    }
    return 1;
}
