#include "types.h"
extern u8 *func_020672ec(void);
extern s32 func_02066f08(void *, s32, s32, s32, s32);
extern s32 func_0205d820(void);
s32 func_0206d710(s32 a, s32 b, s32 c, s32 d)
{
    if (func_02066f08(func_020672ec() + 0x1b8 + 0x9c00, a, b, c, d) == 0) return 0;
    return func_0205d820();
}
