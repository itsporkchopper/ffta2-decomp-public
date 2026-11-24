#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddbc[];
extern void func_02103df8(void *, s32);
extern void Mem_Free(s32);
typedef struct { u8 pad[0x120]; void *f120; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d964c(S *s)
{
    s32 a;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211ddbc, &a);
    func_02103df8(w->f120, a);
    Mem_Free(a);
    return 2;
}
