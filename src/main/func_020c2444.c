#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern s32 func_020459b0(void *, s32);
s32 func_020c2444(S *s)
{
    u32 buf;
    s32 n = 0, i;
    i = 0;
    goto c;
t:
    if (func_020459b0(&buf, i) != 0) n++;
    i++;
c:
    if (i < 7) goto t;
    s->f208 = 7 - n;
    return 2;
}
