#include "types.h"

extern void Battle_ClearArrowFrameAndInstances(void);

s32 Battle_ClearArrowFrameAndInstancesCallback(void)
{
    Battle_ClearArrowFrameAndInstances();
    return 2;
}
