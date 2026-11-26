#include "types.h"

extern u32 gWhParentParam[];

void WH_SetGameGroupId(u32 a)
{
    gWhParentParam[2] = a;
}
