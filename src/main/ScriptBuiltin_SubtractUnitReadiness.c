#include "battle_slot.h"
#include "battle_context.h"
#include "script_vm.h"
extern const char gScriptBuiltinSubtractUnitReadinessArgumentFormatStorage[];
extern BattleSlot *Unit_GetProperty(s32 unit, s32 propertyId);
extern BattleContext *Battle_GetContext(void);
static inline s32 z(s32 unit) { return Unit_GetProperty(unit, 6) == 0; }
s32 ScriptBuiltin_SubtractUnitReadiness(void *self, u32 functionId)
{
    s32 unit, readinessDecrement;
    BattleSlot *battleSlot;
    ScriptVm_ReadArguments(self, gScriptBuiltinSubtractUnitReadinessArgumentFormatStorage, &unit, &readinessDecrement);
    if (!z(unit)) {
        battleSlot = Unit_GetProperty(unit, 1);
        battleSlot->readiness = battleSlot->readiness - readinessDecrement;
        if (battleSlot->readiness < 0) battleSlot->readiness = 0;
        Battle_GetContext()->readinessSubtractedUnit = unit;
    }
    return 2;
}
