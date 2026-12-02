#include "types.h"

extern BOOL UiWindow_IsDefaultNumberAnimationComplete(void);

BOOL EventScript_PollDefaultNumberAnimation(void)
{
    return UiWindow_IsDefaultNumberAnimationComplete();
}
