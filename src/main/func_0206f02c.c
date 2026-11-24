#include "types.h"
extern u8 *Battle_GetContext(void);
BOOL func_0206f02c(void)
{
    return (*(u32 *)(Battle_GetContext() + 0xc930) & 0x20) != 0;
}
