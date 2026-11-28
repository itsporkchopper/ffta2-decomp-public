#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeRefreshUnitResourceAndStatusIconsArgumentFormatStorage[];
extern void MenuGraphics_RefreshUnitResourceAndStatusIcons(s32);
s32 BattleScriptNative_RefreshUnitResourceAndStatusIcons(void *vm, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeRefreshUnitResourceAndStatusIconsArgumentFormatStorage, &a);
    MenuGraphics_RefreshUnitResourceAndStatusIcons(a);
    return 2;
}
