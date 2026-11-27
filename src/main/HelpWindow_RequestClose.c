#include "types.h"
extern u8 gHelpWindowMessageFlagNineSourceStorage[];
extern u8 gHelpWindowObjectId[];
extern void *gHelpWindowTaskHandle;
extern u8 gHelpWindowLastRequestStorage[];
extern void Obj_RequestCloseAndDestroyByIdPointer(void *);
extern void Task_Kill(void *);
extern void MI_CpuFill8(void *, u32, u32);
s32 HelpWindow_RequestClose(void)
{
    if (*(s32 *)(gHelpWindowMessageFlagNineSourceStorage + 8) == -1 || gHelpWindowMessageFlagNineSourceStorage[1] == 0) return 0;
    Obj_RequestCloseAndDestroyByIdPointer(gHelpWindowObjectId);
    if (gHelpWindowTaskHandle != 0) {
        Task_Kill(gHelpWindowTaskHandle);
        gHelpWindowTaskHandle = 0;
    }
    MI_CpuFill8(gHelpWindowLastRequestStorage, 0, 6);
    return 1;
}
