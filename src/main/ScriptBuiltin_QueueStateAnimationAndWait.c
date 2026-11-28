#include "types.h"
extern u8 *Battle_GetContext(void);
extern void ScriptVm_ReadArguments(void *, const void *, ...);
extern u32 UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_QueueStateAnimation(u8 *, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern const u8 gScriptBuiltinQueueStateAnimationAndWaitArgumentFormat[];
s32 ScriptBuiltin_QueueStateAnimationAndWait(void *self, u32 functionId)
{
    u32 v;
    u32 h;
    ScriptVm_ReadArguments(self, gScriptBuiltinQueueStateAnimationAndWaitArgumentFormat, &v);
    h = UnitActor_FindByUnit(Battle_GetContext() + 0x9db8, v);
    if (h != 0) {
        UnitActor_QueueStateAnimation(Battle_GetContext() + 0x9db8, h, 0);
        h = 1;
        goto cond;
    body:
        (*(void (**)(u32))(*(u8 **)(Battle_GetContext() + 0xc90c) + 0xc))(h);
    cond:
        if (UnitActor_IsQueueEmptyByUnit(Battle_GetContext() + 0x9db8, v) == 0) goto body;
    }
    return 2;
}
