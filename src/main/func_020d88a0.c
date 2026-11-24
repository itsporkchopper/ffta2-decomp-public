#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dce4[];
extern void func_02027b10(void *, s32);
typedef struct { u8 pad[0x110]; void *f110; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d88a0(S *s)
{
    s32 a;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dce4, &a);
    func_02027b10(w->f110, a);
    return 2;
}
