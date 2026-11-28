#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptUpdateUnitActorAfterimagesArgumentFormat[];
extern void *List_FindByKey(void *, s32);
extern void UnitActorAfterimage_Update(void *);
typedef struct { u8 pad[0x11c]; void *afterimages; } AfterimageContextAccess;
typedef struct { u8 pad[0x2d0]; AfterimageContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_UpdateUnitActorAfterimages(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 unit, mode;
    AfterimageContextAccess *context = vmView->context;
    void *afterimages;
    ScriptVm_ReadArguments(vmView, gBattleScriptUpdateUnitActorAfterimagesArgumentFormat, &unit, &mode);
    afterimages = List_FindByKey(context->afterimages, unit);
    if (mode == 0) UnitActorAfterimage_Update(afterimages);
    return 2;
}
