#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddec[];
extern void func_020a0798(u32);
extern void func_020904b4(s32);
s32 BattleScriptNative_SetMapCursorModeFromBoolean(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211ddec, &a);
    func_020a0798((a != 0 ? 4 : 0) & 0xff);
    func_020904b4(0);
    return 2;
}
