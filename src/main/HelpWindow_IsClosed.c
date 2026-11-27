#include "types.h"
extern s32 HelpWindow_IsCreated(void);
extern s32 HelpWindow_GetState(void);
extern s32 HelpWindow_IsRequestUpdateComplete(void);
s32 HelpWindow_IsClosed(void)
{
    if (HelpWindow_IsCreated() == 0) {
        if (HelpWindow_GetState() == 6) {
            if (HelpWindow_IsRequestUpdateComplete() != 0) return 1;
        }
    }
    return 0;
}
