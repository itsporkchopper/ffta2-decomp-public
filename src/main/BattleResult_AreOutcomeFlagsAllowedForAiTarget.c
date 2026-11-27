#include "types.h"
s32 BattleResult_AreOutcomeFlagsAllowedForAiTarget(u32 v)
{
    u32 m = v & 7;
    if (m == 1 || (v & 0x40) || (v & 0x400)) return 0;
    if (m == 0) {
        if (v & 8) return 0;
    }
    return 1;
}
