#include "types.h"
extern u8 data_0211e0ec[];
extern u32 gHelpWindowTaskHandle;
extern u8 gHelpWindowLastRequestStorage[];
extern void MI_CpuFill8(void *, u32, u32);
void HelpWindow_InitializeState(void)
{
    *(s32 *)(data_0211e0ec + 8) = -1;
    gHelpWindowTaskHandle = 0;
    MI_CpuFill8(gHelpWindowLastRequestStorage, 0, 6);
    data_0211e0ec[1] = 1;
    data_0211e0ec[0] = 1;
}
