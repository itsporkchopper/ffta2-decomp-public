#include "types.h"
extern const char data_0211c654[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_EnableCursorHeightWindow(void);
extern void func_0206d6d8(void);
s32 func_0206b300(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c654, &a);
    if (a != 0) Battle_EnableCursorHeightWindow(); else func_0206d6d8();
    return 2;
}
