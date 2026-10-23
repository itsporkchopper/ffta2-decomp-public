#include "types.h"
extern s32 func_020d0bf8(u32 v);
BOOL func_020f513c(u32 id)
{
    if (id >= 0x200) return 0;
    return func_020d0bf8((u16)(id + 0x2e0)) != 0;
}
