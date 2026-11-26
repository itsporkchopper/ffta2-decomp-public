#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
extern const char gBattleScriptGetUnitActorAnimationAndDirectionArgumentFormat[];
extern s32 UnitActor_GetAnimationId(void);
extern s32 UnitActor_GetDirection(void *);
s32 BattleScriptNative_GetUnitActorAnimationAndDirection(void *s)
{
    s32 a;
    s32 *b, *c;
    void *p;
    ScriptVm_ReadArguments(s, gBattleScriptGetUnitActorAnimationAndDirectionArgumentFormat, &a, &b, &c);
    p = UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a);
    *b = UnitActor_GetAnimationId();
    *c = UnitActor_GetDirection(p);
    return 2;
}
