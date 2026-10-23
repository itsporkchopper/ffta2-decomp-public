#include "types.h"
extern u8 *func_02083348(void);
u8 func_020ef41c(void)
{
    s32 v = func_02083348()[0x40];
    s32 m = v % 20;
    if (m != 0) return m;
    return 20;
}
