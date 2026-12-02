#include "types.h"
#include "script_vm.h"
typedef struct { void *scriptVm; } O;
extern const char gBattleScriptUnitDisplacementHookArgumentFormatStorage[];
extern u32 Unit_GetProperty(u32, u32);
static inline BOOL c6(u32 id) { return Unit_GetProperty(id, 6) == 0; }
static inline BOOL c8(u32 id, u32 m) { return (Unit_GetProperty(id, 8) & m) != 0; }
s32 BattleScript_CallUnitDisplacementHook(O *scriptContext, u32 sourceUnit, u32 displacedUnit)
{
    if (c6(sourceUnit)) return 0;
    if (c8(sourceUnit, 0x20)) return 0;
    if (c8(sourceUnit, 1)) return 0;
    ScriptVm_PushArguments(scriptContext->scriptVm, gBattleScriptUnitDisplacementHookArgumentFormatStorage, sourceUnit, displacedUnit);
    return ScriptVm_CallFunction(scriptContext->scriptVm, 4, 1);
}
