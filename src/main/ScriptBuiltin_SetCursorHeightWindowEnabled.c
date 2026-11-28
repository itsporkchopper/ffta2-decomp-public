#include "types.h"
extern const char gScriptBuiltinSetCursorHeightWindowEnabledArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void Battle_EnableCursorHeightWindow(void);
extern void Battle_DisableCursorHeightWindow(void);
s32 ScriptBuiltin_SetCursorHeightWindowEnabled(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetCursorHeightWindowEnabledArgumentFormat, &a);
    if (a != 0) Battle_EnableCursorHeightWindow(); else Battle_DisableCursorHeightWindow();
    return 2;
}
