#include "types.h"

extern s32 SystemData_PollLoads(void);
extern s32 MenuGraphics_PollSharedResourceFadeIn(void);
extern s32 Sound_FinishCommonBankLoads(s32 bankMask);

s32 EventScript_PollSceneResourceLoads(void)
{
    s32 systemDataLoadsDone = SystemData_PollLoads();
    s32 sharedResourceFadeInDone = MenuGraphics_PollSharedResourceFadeIn();
    if (systemDataLoadsDone != 0 && sharedResourceFadeInDone != 0) {
        if (Sound_FinishCommonBankLoads(2) != 0) {
            return 1;
        }
    }
    return 0;
}
