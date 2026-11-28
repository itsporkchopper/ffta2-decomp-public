#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptDestroyUnitActorAfterimagesArgumentFormat[];
extern void *List_FindByKey(void *, s32);
extern void *List_Remove(void *, void *);
extern void UnitActorAfterimage_Destroy(void *);
typedef struct { u8 pad[0x11c]; void *afterimages; } AfterimageContextAccess;
typedef struct { u8 pad[0x2d0]; AfterimageContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_DestroyUnitActorAfterimages(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 unit;
    void *afterimages;
    AfterimageContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptDestroyUnitActorAfterimagesArgumentFormat, &unit);
    afterimages = List_FindByKey(context->afterimages, unit);
    context->afterimages = List_Remove(context->afterimages, afterimages);
    UnitActorAfterimage_Destroy(afterimages);
    return 2;
}
