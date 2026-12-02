#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptReleaseDropItemInstanceArgumentFormat[];
extern void DropItemRenderer_ReleaseInstance(void *, s32);
typedef struct { u8 pad[0x128]; u8 f128[1]; } BattleScriptContextAccess;
s32 BattleScriptNative_ReleaseDropItemInstance(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptReleaseDropItemInstanceArgumentFormat, &a);
    DropItemRenderer_ReleaseInstance(context->f128, a);
    return 2;
}
