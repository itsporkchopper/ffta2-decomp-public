#include "battle_context.h"
#include "unit.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinReplaceWorkingEntrySlotArgumentFormat[];
s32 ScriptBuiltin_ReplaceWorkingEntrySlot(void *vm, u32 functionId)
{
    s32 slotIndex, unit;
    Unit *replacedUnit;
    ScriptVm_ReadArguments(vm, gScriptBuiltinReplaceWorkingEntrySlotArgumentFormat, &slotIndex, &unit);
    if (slotIndex < 6) {
        replacedUnit = (Unit *)Battle_GetContext()->entrySlotWorkBuffer[slotIndex];
        Battle_GetContext()->entrySlotWorkBuffer[slotIndex] = unit;
        if (replacedUnit != 0) replacedUnit->flags &= ~0x200;
    }
    return 2;
}
