#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char data_0211d49c[];
extern void *data_02131168;
extern s32 func_020c98f4(void *, s32, s32);
s32 func_020c25b4(S *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211d49c, &a, &b);
    s->f208 = func_020c98f4(data_02131168, a, b);
    return 2;
}
