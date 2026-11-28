#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 result; } S;
extern const char gBattleScriptNativeGetUnitActorColorArgumentFormat[];
extern u32 UnitActor_GetColor(void *);
s32 BattleScriptNative_GetUnitActorColor(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetUnitActorColorArgumentFormat, &unit);
    vmView->result = UnitActor_GetColor(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit));
    return 2;
}
