#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeDestroyItemIconInstanceArgumentFormat[];
extern void ItemIconRenderer_RemoveInstance(void *, s32);
extern void Mem_Free(s32);
typedef struct { u8 pad[0x120]; void *f120; } W;
typedef struct { u8 pad[0x2d0]; W *f2d0; } S;
s32 BattleScriptNative_DestroyItemIconInstance(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a;
    W *w = vmView->f2d0;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeDestroyItemIconInstanceArgumentFormat, &a);
    ItemIconRenderer_RemoveInstance(w->f120, a);
    Mem_Free(a);
    return 2;
}
