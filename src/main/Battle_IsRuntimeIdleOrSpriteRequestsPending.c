#include "types.h"
extern u8 *Battle_GetContext(void);
BOOL Battle_IsRuntimeIdleOrSpriteRequestsPending(void)
{
    if (*(s32 *)(Battle_GetContext() + 0x3dd0) != 0) return 1;
    return *(s8 *)(Battle_GetContext() + 0xc93c) == 0;
}
