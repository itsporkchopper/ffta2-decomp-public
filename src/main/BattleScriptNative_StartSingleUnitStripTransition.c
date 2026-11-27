#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de60[];
extern void MenuGraphics_StartUnitStripUnitListTransition(s32 *, s32, s32);
s32 BattleScriptNative_StartSingleUnitStripTransition(void *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211de60, &a);
    MenuGraphics_StartUnitStripUnitListTransition(&a, 1, 1);
    return 2;
}
