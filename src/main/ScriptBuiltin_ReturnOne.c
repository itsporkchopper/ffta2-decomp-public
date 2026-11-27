#include "types.h"
s32 ScriptBuiltin_ReturnOne(u8 *self)
{
    *(u32 *)(self + 0x208) = 1;
    return 2;
}
