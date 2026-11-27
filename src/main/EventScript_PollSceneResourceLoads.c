#include "types.h"

extern s32 SystemData_PollLoads(void);
extern s32 MenuGraphics_PollSharedResourceFadeIn(void);
extern s32 Sound_FinishCommonBankLoads(s32 a);

s32 EventScript_PollSceneResourceLoads(void)
{
    s32 a = SystemData_PollLoads();
    s32 b = MenuGraphics_PollSharedResourceFadeIn();
    if (a != 0 && b != 0) {
        if (Sound_FinishCommonBankLoads(2) != 0) {
            return 1;
        }
    }
    return 0;
}
