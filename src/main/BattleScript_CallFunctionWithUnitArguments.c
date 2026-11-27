#include "types.h"
typedef struct { void *f0; } O;
extern const char gBattleScriptUnitFunctionArgumentsFormat[];
extern u32 Unit_GetProperty(u32, u32);
extern void ScriptVm_PushArguments(void *, const char *, u32, u32);
extern s32 ScriptVm_CallFunction(void *, u32, u32);
static inline BOOL c6(u32 id) { return Unit_GetProperty(id, 6) == 0; }
static inline BOOL c8(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleScript_CallFunctionWithUnitArguments(O *o, u32 id, u32 b)
{
    if (c6(id)) return 0;
    if (c8(id, 0x20)) return 0;
    ScriptVm_PushArguments(o->f0, gBattleScriptUnitFunctionArgumentsFormat, id, b);
    return ScriptVm_CallFunction(o->f0, 1, 1);
}
