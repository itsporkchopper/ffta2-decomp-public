#include "types.h"

extern s32 MenuTransition_IsIdle(void);

s32 ItemInfo_IsMenuTransitionIdle(void)
{
    return MenuTransition_IsIdle();
}
