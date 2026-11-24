#include "types.h"

extern u8 *Battle_GetContext(void);

u32 Battle_GetContextUnit(void)
{
    return *(u32 *)(Battle_GetContext() + 0xc918);
}
