#include "types.h"

extern u8 *Battle_GetContext(void);

u32 func_020b58bc(void)
{
    return *(u32 *)(Battle_GetContext() + 0xc918);
}
