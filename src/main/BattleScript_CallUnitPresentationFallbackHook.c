#include "types.h"
typedef struct { void *f0; } O;
extern const char gBattleScriptUnitPresentationFallbackHookArgumentFormatStorage[];
extern u32 Unit_GetProperty(u32, u32);
extern void ScriptVm_PushArguments(void *, const char *, u32, u32, u32);
extern s32 ScriptVm_CallFunction(void *, u32, u32);
static inline BOOL c8(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleScript_CallUnitPresentationFallbackHook(O *o, u32 id, u32 b, u32 c)
{
    if (c8(id, 1)) return 0;
    ScriptVm_PushArguments(o->f0, gBattleScriptUnitPresentationFallbackHookArgumentFormatStorage, id, b, c);
    return ScriptVm_CallFunction(o->f0, 5, 1);
}
