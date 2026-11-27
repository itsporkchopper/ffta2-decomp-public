#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de0c[];
extern void func_0206e1b8(s32, s32, u32, u32);
s32 BattleScriptNative_QueueUnitActorPaletteTint(void *s)
{
    s32 a, b, c, d;
    ScriptVm_ReadArguments(s, data_0211de0c, &a, &b, &c, &d);
    func_0206e1b8(a, b, c & 0xff, (u16)d);
    return 2;
}
