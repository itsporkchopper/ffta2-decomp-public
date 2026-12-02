#include "types.h"
extern void DropItemRenderer_Init(void *);
extern void DropItemRenderer_WaitForLoad(void *, u32);
typedef struct { u32 waitContext; u8 pad[0x124]; u8 dropItemRenderer[1]; } W;
#include "script_vm.h"
s32 BattleScriptNative_InitDropItemRenderer(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    W *clientContext = vmView->clientContext;
    DropItemRenderer_Init(clientContext->dropItemRenderer);
    DropItemRenderer_WaitForLoad(clientContext->dropItemRenderer, clientContext->waitContext);
    return 2;
}
