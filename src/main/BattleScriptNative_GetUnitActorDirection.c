#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 result; } BattleScriptVmAccess;
extern const char gBattleScriptGetUnitActorDirectionArgumentFormat[];
extern u32 UnitActor_GetDirection(void *);
s32 BattleScriptNative_GetUnitActorDirection(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 unitKey;
    ScriptVm_ReadArguments(vmView, gBattleScriptGetUnitActorDirectionArgumentFormat, &unitKey);
    vmView->result = UnitActor_GetDirection(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unitKey));
    return 2;
}
