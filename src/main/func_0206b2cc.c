#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211c650[];
extern void func_020666e4(s32);
s32 func_0206b2cc(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c650, &a);
    func_020666e4(a);
    return 2;
}
