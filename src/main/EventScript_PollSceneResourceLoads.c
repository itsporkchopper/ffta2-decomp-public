#include "types.h"

extern s32 SystemData_PollLoads(void);
extern s32 func_020a9fd4(void);
extern s32 Sound_FinishCommonBankLoads(s32 a);

s32 EventScript_PollSceneResourceLoads(void)
{
    s32 a = SystemData_PollLoads();
    s32 b = func_020a9fd4();
    if (a != 0 && b != 0) {
        if (Sound_FinishCommonBankLoads(2) != 0) {
            return 1;
        }
    }
    return 0;
}
