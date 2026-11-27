#include "types.h"
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
extern u32 gHelpWindowTaskHandle;
extern u8 gHelpWindowLastRequestStorage[];
extern void MI_CpuFill8(void *, u32, u32);
void HelpWindow_InitializeState(void)
{
    *(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8) = -1;
    gHelpWindowTaskHandle = 0;
    MI_CpuFill8(gHelpWindowLastRequestStorage, 0, 6);
    gHelpWindowMessageFlagNineSourceStorage[1] = 1;
    gHelpWindowMessageFlagNineSourceStorage[0] = 1;
}
