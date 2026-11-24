#include "types.h"
extern u8 *Battle_GetContext(void);
void func_0206f068(void)
{
    *(u32 *)(Battle_GetContext() + 0xc930) &= ~0x20;
}
