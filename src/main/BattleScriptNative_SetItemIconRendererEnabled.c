#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetItemIconRendererEnabledArgumentFormat[];
extern void *Mem_AllocHeap5(s32);
extern void ItemIconRenderer_Init(void *);
extern s32 ItemIconRenderer_AreLoadsComplete(void *);
extern void ItemIconRenderer_DestroyOwned(void *);
typedef struct { void (*f)(s32); } X;
typedef struct { struct { u8 pad[0xc]; void (*f)(s32); } *vt; u8 pad[0x11c]; void *itemIconRenderer; } BattleScriptContextAccess;
typedef struct { u8 pad[0x2d0]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_SetItemIconRendererEnabled(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 enableRequest;
    BattleScriptContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptSetItemIconRendererEnabledArgumentFormat, &enableRequest);
    if (enableRequest != 0) {
        if (context->itemIconRenderer == 0) {
            context->itemIconRenderer = Mem_AllocHeap5(0x118);
            ItemIconRenderer_Init(context->itemIconRenderer);
            goto c1;
b1:
            context->vt->f(1);
c1:
            if (ItemIconRenderer_AreLoadsComplete(context->itemIconRenderer) == 0) goto b1;
        }
    } else {
        if (context->itemIconRenderer != 0) {
            goto c2;
b2:
            context->vt->f(1);
c2:
            if (ItemIconRenderer_AreLoadsComplete(context->itemIconRenderer) == 0) goto b2;
            ItemIconRenderer_DestroyOwned(context->itemIconRenderer);
            context->itemIconRenderer = 0;
        }
    }
    return 2;
}
