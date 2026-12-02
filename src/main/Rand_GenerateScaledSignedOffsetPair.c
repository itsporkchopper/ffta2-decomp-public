#include "types.h"
extern u32 Rand_NextU32(u32 a);
extern s32 abs(s32 x);
#include "battle_action.h"

void Rand_GenerateScaledSignedOffsetPair(AiActionCandidate *candidate, s32 *primaryValueRollOut, s32 *secondaryValueRollOut)
{
    s32 t, v, sc;
    *primaryValueRollOut = candidate->targetPrimaryValueEstimate;
    *secondaryValueRollOut = candidate->targetSecondaryValueEstimate;
    v = *primaryValueRollOut;
    sc = candidate->averageHitChance;
    if (v != 0) {
        t = v * sc / 100;
        if (t == 0) {
            if (v > 0) *primaryValueRollOut = 1; else *primaryValueRollOut = -1;
        } else {
            *primaryValueRollOut = t;
        }
    }
    v = *secondaryValueRollOut;
    if (v != 0) {
        t = v * sc / 100;
        if (t == 0) {
            if (v > 0) *secondaryValueRollOut = 1; else *secondaryValueRollOut = -1;
        } else {
            *secondaryValueRollOut = t;
        }
    }
    v = *primaryValueRollOut;
    if (v > 0) {
        *primaryValueRollOut = Rand_NextU32(0) % abs(v) + 1;
    } else if (v < 0) {
        *primaryValueRollOut = -(Rand_NextU32(0) % abs(v)) - 1;
    }
    v = *secondaryValueRollOut;
    if (v > 0) {
        *secondaryValueRollOut = Rand_NextU32(0) % abs(v) + 1;
    } else if (v < 0) {
        *secondaryValueRollOut = -(Rand_NextU32(0) % abs(v)) - 1;
    }
}
