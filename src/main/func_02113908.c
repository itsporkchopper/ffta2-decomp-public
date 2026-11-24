#include "types.h"

extern s32 func_020f00f8(void);
extern void Text_SetPrimaryArgument(void);

s32 func_02113908(void)
{
    s32 r = func_020f00f8();
    Text_SetPrimaryArgument();
    return r;
}
