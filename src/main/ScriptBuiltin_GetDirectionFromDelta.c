#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char data_0211d47c[];
extern s32 Dir_FromDelta(s8, s8);
s32 ScriptBuiltin_GetDirectionFromDelta(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211d47c, &a, &b);
    s->f208 = Dir_FromDelta(a, b);
    return 2;
}
