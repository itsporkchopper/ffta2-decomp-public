#include "types.h"
extern u8 *Battle_GetContext(void);
void func_0206f000(u32 v)
{
    *(u32 *)(Battle_GetContext() + 0xc918) = v;
    *(u32 *)(Battle_GetContext() + 0xc930) |= 0x60;
}
