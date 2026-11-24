#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dd1c[];
extern void func_02103318(void *, s32);
typedef struct { u8 pad[0x128]; u8 f128[1]; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 func_020d8e08(S *s)
{
    s32 a;
    W *w = s->f2d0;
    ScriptVm_ReadArguments(s, data_0211dd1c, &a);
    func_02103318(w->f128, a);
    return 2;
}
