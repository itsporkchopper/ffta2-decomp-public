#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
s32 ScriptBuiltin_Op136SetResultZero(void *vmContext, u32 functionId)
{
    S *self = vmContext;
    self->f208 = 0;
    return 2;
}
