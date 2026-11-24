#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211dcd0[];
extern void *List_FindByKey(void *, s32);
extern void UnitActorAfterimage_Update(void *);
typedef struct { u8 pad[0x11c]; void *afterimages; } W;
typedef struct { u8 pad[0x2d0]; W *context; } S;
s32 BattleScriptNative_UpdateUnitActorAfterimages(S *vm)
{
    s32 unit, mode;
    W *context = vm->context;
    void *afterimages;
    ScriptVm_ReadArguments(vm, data_0211dcd0, &unit, &mode);
    afterimages = List_FindByKey(context->afterimages, unit);
    if (mode == 0) UnitActorAfterimage_Update(afterimages);
    return 2;
}
