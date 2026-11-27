#include "types.h"

extern void UiWindow_IsDefaultNumberAnimationComplete(void);

void EventScript_PollDefaultNumberAnimation(void)
{
    UiWindow_IsDefaultNumberAnimationComplete();
}
