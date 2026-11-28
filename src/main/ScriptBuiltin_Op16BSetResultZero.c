#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
s32 ScriptBuiltin_Op16BSetResultZero(void *vmContext, u32 functionId)
{
    S *s = vmContext;
    s->f208 = 0;
    return 2;
}
