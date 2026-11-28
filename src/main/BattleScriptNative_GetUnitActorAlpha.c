#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 integerResult; } S;
extern const char gBattleScriptNativeGetUnitActorAlphaArgumentFormat[];
s32 BattleScriptNative_GetUnitActorAlpha(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 unit;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeGetUnitActorAlphaArgumentFormat, &unit);
    vmView->integerResult = *((u8 *)UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit) + 0x5a);
    return 2;
}
