#include "types.h"
extern const char gScriptBuiltinSetUnitStripEntryFlagArgumentFormat[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void MenuGraphics_SetUnitStripEntryFlag(s32, s32);
s32 ScriptBuiltin_SetUnitStripEntryFlag(void *vm, u32 functionId)
{
    s32 b;
    s32 a;
    ScriptVm_ReadArguments(vm, gScriptBuiltinSetUnitStripEntryFlagArgumentFormat, &a, &b);
    if (b != 0) {
        MenuGraphics_SetUnitStripEntryFlag(a, 1);
    } else {
        MenuGraphics_SetUnitStripEntryFlag(a, 0);
    }
    return 2;
}
