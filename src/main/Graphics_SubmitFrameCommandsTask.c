#include "types.h"
extern s32 Graphics_GetProjectionMatrixStorage(void);
extern void Graphics_SubmitAndResetCommands(s32, s32);
void Graphics_SubmitFrameCommandsTask(void)
{
    Graphics_SubmitAndResetCommands(0, Graphics_GetProjectionMatrixStorage());
}
