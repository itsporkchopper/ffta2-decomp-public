#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeDestroyItemIconInstanceArgumentFormat[];
extern void ItemIconRenderer_RemoveInstance(void *, s32);
extern void Mem_Free(s32);
typedef struct { u8 pad[0x120]; void *itemIconRenderer; } W;
s32 BattleScriptNative_DestroyItemIconInstance(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 instanceNode;
    W *clientContext = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeDestroyItemIconInstanceArgumentFormat, &instanceNode);
    ItemIconRenderer_RemoveInstance(clientContext->itemIconRenderer, instanceNode);
    Mem_Free(instanceNode);
    return 2;
}
