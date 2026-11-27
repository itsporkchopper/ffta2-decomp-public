#include "types.h"
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern void func_020a0798(u8);
extern const u8 data_0211c4e8[];
s32 ScriptBuiltin_SetMapCursorModeFromBoolean(void *self)
{
    u32 a;
    ScriptVm_ReadArguments(self, data_0211c4e8, &a);
    func_020a0798(a != 0);
    return 2;
}
