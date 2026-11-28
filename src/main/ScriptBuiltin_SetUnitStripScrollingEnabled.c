#include "types.h"
extern const char gScriptBuiltinSetUnitStripScrollingEnabledArgumentFormatStorage[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void MenuGraphics_SetUnitStripScrollingEnabled(s32 a);
s32 ScriptBuiltin_SetUnitStripScrollingEnabled(void *self, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(self, gScriptBuiltinSetUnitStripScrollingEnabledArgumentFormatStorage, &a);
    MenuGraphics_SetUnitStripScrollingEnabled(a != 0);
    return 2;
}
