#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptGetDirectionFromDeltaArgumentFormat[];
extern u32 Dir_FromDelta(s32, s32);
s32 BattleScriptNative_GetDirectionFromDelta(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gBattleScriptGetDirectionFromDeltaArgumentFormat, &a, &b);
    vmView->intResult = Dir_FromDelta((s8)a, (s8)b);
    return 2;
}
