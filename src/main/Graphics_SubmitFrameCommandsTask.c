#include "types.h"
extern s32 func_0203c118(void);
extern void Graphics_SubmitAndResetCommands(s32, s32);
void Graphics_SubmitFrameCommandsTask(void)
{
    Graphics_SubmitAndResetCommands(0, func_0203c118());
}
