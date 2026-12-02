#include "types.h"
#include "script_vm.h"
#include "unit_actor_afterimage.h"
extern const char gBattleScriptDestroyUnitActorAfterimagesArgumentFormat[];
extern UnitActorAfterimage *List_FindByKey(UnitActorAfterimage *, s32);
extern UnitActorAfterimage *List_Remove(UnitActorAfterimage *, UnitActorAfterimage *);
s32 BattleScriptNative_DestroyUnitActorAfterimages(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit;
    UnitActorAfterimage *afterimages;
    BattleScriptAfterimageContext *context = vmView->clientContext;
    ScriptVm_ReadArguments(vmView, gBattleScriptDestroyUnitActorAfterimagesArgumentFormat, &unit);
    afterimages = List_FindByKey(context->afterimages, unit);
    context->afterimages = List_Remove(context->afterimages, afterimages);
    UnitActorAfterimage_Destroy(afterimages);
    return 2;
}
