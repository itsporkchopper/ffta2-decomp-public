#include "types.h"
extern const char data_0211c558[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_020adc48(s32 a);
s32 ScriptBuiltin_SetUnitStripScrollingEnabled(void *self)
{
    s32 a;
    ScriptVm_ReadArguments(self, data_0211c558, &a);
    func_020adc48(a != 0);
    return 2;
}
