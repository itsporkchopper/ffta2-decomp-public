#include "types.h"
extern u8 *func_020672ec(void);
extern void *func_0205d828(void *, s32);
extern s32 func_0205915c(void);
s32 func_0206d4e8(s32 a)
{
    if (func_0205d828(func_020672ec() + 0x1b8 + 0x9c00, a) == 0) return 0;
    return func_0205915c();
}
