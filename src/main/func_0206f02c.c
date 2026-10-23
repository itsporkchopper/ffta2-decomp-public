#include "types.h"
extern u8 *func_020672ec(void);
BOOL func_0206f02c(void)
{
    return (*(u32 *)(func_020672ec() + 0xc930) & 0x20) != 0;
}
