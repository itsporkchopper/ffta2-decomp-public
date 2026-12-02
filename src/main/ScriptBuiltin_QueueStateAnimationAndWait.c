#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern u32 UnitActor_FindByUnit(u8 *, u32);
extern void UnitActor_QueueStateAnimation(u8 *, u32, u32);
extern s32 UnitActor_IsQueueEmptyByUnit(u8 *, u32);
extern const u8 gScriptBuiltinQueueStateAnimationAndWaitArgumentFormat[];
s32 ScriptBuiltin_QueueStateAnimationAndWait(void *self, u32 functionId)
{
    u32 unit;
    u32 h;
    ScriptVm_ReadArguments(self, gScriptBuiltinQueueStateAnimationAndWaitArgumentFormat, &unit);
    h = UnitActor_FindByUnit((u8 *)&Battle_GetContext()->actorManager, unit);
    if (h != 0) {
        UnitActor_QueueStateAnimation((u8 *)&Battle_GetContext()->actorManager, h, 0);
        h = 1;
        goto cond;
    body:
        (*(void (**)(u32))((u8 *)Battle_GetContext()->task + 0xc))(h);
    cond:
        if (UnitActor_IsQueueEmptyByUnit((u8 *)&Battle_GetContext()->actorManager, unit) == 0) goto body;
    }
    return 2;
}
