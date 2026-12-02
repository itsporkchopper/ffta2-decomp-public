#include "script_vm.h"
extern const char gBattleScriptNativeReadConfiguredPositionAndFlagArgumentFormat[];
extern s32 Dir_ReadPositionAndTestFlag(u8 *, s32);
s32 BattleScriptNative_ReadConfiguredPositionAndFlag(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    s32 *b, *c;
    u8 buf[2];
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeReadConfiguredPositionAndFlagArgumentFormat, &a, &b, &c);
    vmView->intResult = Dir_ReadPositionAndTestFlag(buf, a);
    *b = buf[0];
    *c = buf[1];
    return 2;
}
