#include "types.h"
extern u8 *func_020672ec(void);
BOOL func_0206f084(void)
{
    if (*(s32 *)(func_020672ec() + 0x3dd0) != 0) return 1;
    return *(s8 *)(func_020672ec() + 0xc93c) == 0;
}
