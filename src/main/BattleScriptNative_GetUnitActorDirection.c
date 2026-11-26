#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern u8 *Battle_GetContext(void);
extern void *UnitActor_FindByUnit(void *, s32);
typedef struct { u8 pad[0x208]; u32 f208; } S;
extern const char gBattleScriptGetUnitActorDirectionArgumentFormat[];
extern u32 UnitActor_GetDirection(void *);
s32 BattleScriptNative_GetUnitActorDirection(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, gBattleScriptGetUnitActorDirectionArgumentFormat, &a);
    s->f208 = UnitActor_GetDirection(UnitActor_FindByUnit(Battle_GetContext() + 0x1b8 + 0x9c00, a));
    return 2;
}
