#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern const char data_0211c660[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 func_020a0788(void);
extern void func_020a0798(u32);
s32 func_0206b414(S *s)
{
    u32 a;
    ScriptVm_ReadArguments(s, data_0211c660, &a);
    s->f208 = func_020a0788();
    func_020a0798((u8)a);
    return 2;
}
