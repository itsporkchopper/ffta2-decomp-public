#include "types.h"

extern u32 Rand_NextU32(s32 x);

u8 Unit_AdjustGeneratedGrowthStage(s32 growthStage, u32 flags)
{
    u32 randomStep;
    if (flags & 1) {
        if (flags & 2) {
            growthStage++;
        } else {
            randomStep = Rand_NextU32(0) % 3;
            if (randomStep == 0) {
                growthStage++;
            } else if (randomStep == 2) {
                growthStage--;
            }
        }
    }
    if (growthStage > 99) {
        growthStage = 99;
    }
    if (growthStage < 1) {
        growthStage = 1;
    }
    return growthStage;
}
