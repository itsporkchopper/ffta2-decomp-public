#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptDestroyUnitActorAfterimagesArgumentFormat[];
extern void *List_FindByKey(void *, s32);
extern void *List_Remove(void *, void *);
extern void UnitActorAfterimage_Destroy(void *);
typedef struct { u8 pad[0x11c]; void *afterimages; } W;
typedef struct { u8 pad[0x2d0]; W *context; } S;
s32 BattleScriptNative_DestroyUnitActorAfterimages(S *vm)
{
    s32 unit;
    void *afterimages;
    W *context = vm->context;
    ScriptVm_ReadArguments(vm, gBattleScriptDestroyUnitActorAfterimagesArgumentFormat, &unit);
    afterimages = List_FindByKey(context->afterimages, unit);
    context->afterimages = List_Remove(context->afterimages, afterimages);
    UnitActorAfterimage_Destroy(afterimages);
    return 2;
}
