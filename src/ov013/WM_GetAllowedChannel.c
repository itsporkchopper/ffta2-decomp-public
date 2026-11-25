#include "types.h"

extern s32 func_ov013_021361cc(void);

u32 func_ov013_02136980(void)
{
    if (func_ov013_021361cc() != 0) return 0x8000;
    return *(u16 *)0x27ffcfa;
}
