#include "types.h"

extern void Battle_ClearArrowFrameAndInstances(void);

s32 Battle_ClearArrowFrameAndInstancesCallback(void *vmContext, u32 functionId)
{
    Battle_ClearArrowFrameAndInstances();
    return 2;
}
