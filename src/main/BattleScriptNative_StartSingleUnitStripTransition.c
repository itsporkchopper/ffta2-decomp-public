#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeStartSingleUnitStripTransitionArgumentFormat[];
extern void MenuGraphics_StartUnitStripUnitListTransition(s32 *, s32, s32);
s32 BattleScriptNative_StartSingleUnitStripTransition(void *s, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(s, gBattleScriptNativeStartSingleUnitStripTransitionArgumentFormat, &a);
    MenuGraphics_StartUnitStripUnitListTransition(&a, 1, 1);
    return 2;
}
