#include "battle_context.h"
#include "script_vm.h"
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinGetWorkingEntrySlotArgumentFormat[];
s32 ScriptBuiltin_GetWorkingEntrySlot(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 slotIndex;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetWorkingEntrySlotArgumentFormat, &slotIndex);
    vmView->intResult = 0;
    if (slotIndex < 6) vmView->intResult = ((s32 *)(*(u8 * *)&Battle_GetContext()->entrySlotWorkBuffer))[slotIndex];
    return 2;
}
