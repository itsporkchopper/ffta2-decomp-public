#include "types.h"
typedef struct { void *f0; } O;
extern const char gBattleScriptEntryFunctionArgumentsFormat[];
extern void ScriptVm_PushArguments(void *, const char *, u32, u32, u32, u32, u32, u32, u32);
extern void ScriptVm_CallFunction(void *, u32, u32);
void BattleScript_CallEntryFunctionWithArguments(O *o, u32 a, u32 b, u32 c, u32 d, u32 e, u16 f, u32 g)
{
    ScriptVm_PushArguments(o->f0, gBattleScriptEntryFunctionArgumentsFormat, a, b, c, d, e, f, g);
    ScriptVm_CallFunction(o->f0, 0, 1);
}
