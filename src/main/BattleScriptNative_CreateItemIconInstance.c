#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptCreateItemIconInstanceArgumentFormat[];
extern void *Mem_AllocHeap5(s32);
extern void ItemIconRenderer_RetainResource(void *, u32);
extern s32 ItemIconRenderer_AreLoadsComplete(void *);
extern void ItemIconInstance_Init(void *, void *, u32);
extern void ItemIconRenderer_AddInstance(void *, void *);
typedef struct { struct { u8 pad[0xc]; void (*yield)(s32); } *yieldTask; u8 pad[0x11c]; void *itemIconRenderer; } BattleScriptContextAccess;
s32 BattleScriptNative_CreateItemIconInstance(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 iconKey;
    void *instance;
    BattleScriptContextAccess *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptCreateItemIconInstanceArgumentFormat, &iconKey);
    ItemIconRenderer_RetainResource(context->itemIconRenderer, (u16)iconKey);
    goto cond;
body:
    context->yieldTask->yield(1);
cond:
    if (ItemIconRenderer_AreLoadsComplete(context->itemIconRenderer) == 0) goto body;
    instance = Mem_AllocHeap5(0x38);
    ItemIconInstance_Init(context->itemIconRenderer, instance, (u16)iconKey);
    ItemIconRenderer_AddInstance(context->itemIconRenderer, instance);
    vmView->intResult = (s32)instance;
    return 2;
}
