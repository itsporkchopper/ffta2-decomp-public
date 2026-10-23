#include "types.h"
extern void *func_020f21b8(u32 id);
extern s32 func_020f2330(void *r);
s32 func_020f524c(u32 id)
{
    if (id >= 0x200) return 0;
    return func_020f2330(func_020f21b8(id));
}
