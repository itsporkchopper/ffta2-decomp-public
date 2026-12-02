#include "script_vm.h"
extern const char gBattleScriptNativeFindConfiguredPositionGroupArgumentFormat[];
extern s32 Dir_FindConfiguredPositionGroup(u8 *);
s32 BattleScriptNative_FindConfiguredPositionGroup(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a, b;
    u8 v[2];
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeFindConfiguredPositionGroupArgumentFormat, &a, &b);
    v[0] = a;
    v[1] = b;
    vmView->intResult = Dir_FindConfiguredPositionGroup(v);
    return 2;
}
