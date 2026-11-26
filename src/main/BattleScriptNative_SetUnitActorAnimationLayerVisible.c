#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern const char gBattleScriptSetUnitActorAnimationLayerVisibleArgumentFormat[];
extern void *UnitActor_FindByUnit(void *, s32);
extern void UnitActor_SetAnimationLayerVisible(void *, u32, s32, s32);
s32 BattleScriptNative_SetUnitActorAnimationLayerVisible(void *s)
{
    s32 a, b, c, d;
    void *o;
    ScriptVm_ReadArguments(s, gBattleScriptSetUnitActorAnimationLayerVisibleArgumentFormat, &a, &b, &c, &d);
    o = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    if (o != 0) UnitActor_SetAnimationLayerVisible(o, (u16)b, c, d);
    return 2;
}
