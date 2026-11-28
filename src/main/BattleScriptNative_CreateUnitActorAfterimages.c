#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptCreateUnitActorAfterimagesArgumentFormat[];
extern void *Mem_AllocHeap5(u32);
extern void MI_CpuFill8(void *, s32, u32);
extern void *List_Prepend(void *, void *);
typedef struct { u8 pad[0xc]; s32 unitKey; void *actor; s16 capacity; u8 p[2]; s16 color; } AfterimageEntryAccess;
typedef struct { u8 pad[0x11c]; void *afterimages; } AfterimageContextAccess;
typedef struct { u8 pad[0x2d0]; AfterimageContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_CreateUnitActorAfterimages(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 unit, capacity;
    s32 color;
    AfterimageEntryAccess *afterimages;
    u32 extraSnapshotBytes;
    AfterimageContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptCreateUnitActorAfterimagesArgumentFormat, &unit, &capacity, &color);
    extraSnapshotBytes = (capacity - 1) * 0x54;
    afterimages = Mem_AllocHeap5(extraSnapshotBytes + 0x70);
    MI_CpuFill8(afterimages, 0, extraSnapshotBytes + 0x70);
    afterimages->capacity = capacity;
    afterimages->actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    afterimages->unitKey = unit;
    afterimages->color = color;
    context->afterimages = List_Prepend(context->afterimages, afterimages);
    return 2;
}
