#include "types.h"
typedef struct { u8 pad[0x2d8]; u8 f2d8; } S;
extern const char data_0211c008[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
s32 ScriptBuiltin_DiscardTwoArguments(S *s)
{
    s32 a, b;
    if (s->f2d8 != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(s, data_0211c008, &a, &b);
    return 2;
}
