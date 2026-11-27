#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
s32 ScriptBuiltin_Op134SetResultZero(S *self)
{
    self->f208 = 0;
    return 2;
}
