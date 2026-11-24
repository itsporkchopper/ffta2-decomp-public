#include "types.h"
extern s32 gEventResources[9];
extern void MI_CpuFill8();
void EventScript_InitResourceState(void)
{
    MI_CpuFill8(gEventResources, 0, 0x24);
    gEventResources[0] = -1;
    gEventResources[1] = -1;
    gEventResources[3] = -1;
    gEventResources[4] = -1;
    gEventResources[5] = -1;
    gEventResources[6] = -1;
    gEventResources[7] = -1;
}
