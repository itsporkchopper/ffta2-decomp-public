#include "types.h"
extern void *func_020f21b8(u32 id);
extern s32 func_020f2214(void *r);
s32 MenuWidget_HasNonzeroEntryResultCode(u32 id)
{
    if (id >= 0x200) return 0;
    return func_020f2214(func_020f21b8(id));
}
