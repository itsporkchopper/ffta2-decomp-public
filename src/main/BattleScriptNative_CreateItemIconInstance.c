#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptCreateItemIconInstanceArgumentFormat[];
extern void *Mem_AllocHeap5(s32);
extern void ItemIconRenderer_RetainResource(void *, u32);
extern s32 ItemIconRenderer_AreLoadsComplete(void *);
extern void ItemIconInstance_Init(void *, void *, u32);
extern void ItemIconRenderer_AddInstance(void *, void *);
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; u8 pad[0x11c]; void *itemIconRenderer; } BattleScriptContextAccess;
typedef struct { u8 pad[0x208]; void *result; u8 pad2[0xc4]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_CreateItemIconInstance(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 iconKey;
    void *instance;
    BattleScriptContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptCreateItemIconInstanceArgumentFormat, &iconKey);
    ItemIconRenderer_RetainResource(context->itemIconRenderer, (u16)iconKey);
    goto cond;
body:
    context->vt->f(1);
cond:
    if (ItemIconRenderer_AreLoadsComplete(context->itemIconRenderer) == 0) goto body;
    instance = Mem_AllocHeap5(0x38);
    ItemIconInstance_Init(context->itemIconRenderer, instance, (u16)iconKey);
    ItemIconRenderer_AddInstance(context->itemIconRenderer, instance);
    vmView->result = instance;
    return 2;
}
