#include "types.h"
#include "script_vm.h"
#include "unit_actor_afterimage.h"
extern const char gBattleScriptUpdateUnitActorAfterimagesArgumentFormat[];
extern UnitActorAfterimage *List_FindByKey(UnitActorAfterimage *, s32);
s32 BattleScriptNative_UpdateUnitActorAfterimages(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 unit, mode;
    BattleScriptAfterimageContext *context = vmView->clientContext;
    UnitActorAfterimage *afterimages;
    ScriptVm_ReadArguments(vmView, gBattleScriptUpdateUnitActorAfterimagesArgumentFormat, &unit, &mode);
    afterimages = List_FindByKey(context->afterimages, unit);
    if (mode == 0) UnitActorAfterimage_Update(afterimages);
    return 2;
}
