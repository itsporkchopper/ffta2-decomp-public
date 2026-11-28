#include "types.h"
s32 ScriptBuiltin_ReturnOne(void *vmContext, u32 functionId)
{
    u8 *self = vmContext;
    *(u32 *)(self + 0x208) = 1;
    return 2;
}
