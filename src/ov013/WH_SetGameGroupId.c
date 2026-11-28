#include "types.h"

extern u32 gWhParentParam[];

void WH_SetGameGroupId(u32 gameGroupId)
{
    gWhParentParam[2] = gameGroupId;
}
