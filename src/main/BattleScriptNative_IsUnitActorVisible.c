#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 result; } S;
extern const char gBattleScriptNativeIsUnitActorVisibleArgumentFormat[];
extern u32 UnitActor_IsVisible(void *);
s32 BattleScriptNative_IsUnitActorVisible(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 unit;
    void *actor;
    u32 visible;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeIsUnitActorVisibleArgumentFormat, &unit);
    actor = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, unit);
    if (actor == 0) visible = 0; else visible = UnitActor_IsVisible(actor);
    vmView->result = visible;
    return 2;
}
