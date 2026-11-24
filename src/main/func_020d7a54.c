#include "types.h"
extern const char data_0211dc0c[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_0206e74c(s32, u16, s32);
s32 func_020d7a54(void *self)
{
    s32 a, b, c;
    ScriptVm_ReadArguments(self, data_0211dc0c, &a, &b, &c);
    func_0206e74c(a, b, c);
    return 2;
}
