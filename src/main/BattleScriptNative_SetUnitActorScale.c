#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptSetUnitActorScaleArgumentFormat[];
extern void UnitActor_SetScale(void *, s32, s32);
s32 BattleScriptNative_SetUnitActorScale(void *s)
{
    s32 id;
    float fb, fa;
    void *p;
    float u, v;
    ScriptVm_ReadArguments(s, gBattleScriptSetUnitActorScaleArgumentFormat, &id, &fb, &fa);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, id);
    if (fa > 0) u = 0.5f + 4096.0f * fa; else u = 4096.0f * fa - 0.5f;
    if (fb > 0) v = 0.5f + 4096.0f * fb; else v = 4096.0f * fb - 0.5f;
    UnitActor_SetScale(p, (s32)v, (s32)u);
    return 2;
}
