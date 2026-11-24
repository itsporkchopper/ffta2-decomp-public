#include "types.h"
extern const char data_0211c580[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_020ac718(s32 a);
s32 func_02069c28(void *self)
{
    s32 a, b;
    ScriptVm_ReadArguments(self, data_0211c580, &a, &b);
    if (a & 0x100) func_020ac718(2);
    else if (a & 0x200) func_020ac718(1);
    else if (b & 0x100) func_020ac718(4);
    else if (b & 0x200) func_020ac718(3);
    return 2;
}
