#include "battle_context.h"
#include "script_vm.h"
#include "unit_actor_afterimage.h"
extern BattleContext *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptCreateUnitActorAfterimagesArgumentFormat[];
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, u32);
extern UnitActorAfterimage *List_Prepend(UnitActorAfterimage *, UnitActorAfterimage *);
s32 BattleScriptNative_CreateUnitActorAfterimages(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit, capacity;
    s32 color;
    UnitActorAfterimage *afterimages;
    u32 extraSnapshotBytes;
    BattleScriptAfterimageContext *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptCreateUnitActorAfterimagesArgumentFormat, &unit, &capacity, &color);
    extraSnapshotBytes = ((u32)capacity - 1) * sizeof(SpriteInstance);
    afterimages = Mem_AllocHeap5(extraSnapshotBytes + sizeof(*afterimages) + sizeof(SpriteInstance));
    MI_CpuFill8(afterimages, 0, extraSnapshotBytes + sizeof(*afterimages) + sizeof(SpriteInstance));
    afterimages->capacity = capacity;
    afterimages->actor = UnitActor_FindByUnit(&Battle_GetContext()->actorManager, unit);
    afterimages->unitKey = unit;
    afterimages->color = color;
    context->afterimages = List_Prepend(context->afterimages, afterimages);
    return 2;
}
