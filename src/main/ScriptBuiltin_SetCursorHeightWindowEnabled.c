#include "types.h"
extern const char data_0211c654[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_EnableCursorHeightWindow(void);
extern void Battle_DisableCursorHeightWindow(void);
s32 ScriptBuiltin_SetCursorHeightWindowEnabled(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211c654, &a);
    if (a != 0) Battle_EnableCursorHeightWindow(); else Battle_DisableCursorHeightWindow();
    return 2;
}
