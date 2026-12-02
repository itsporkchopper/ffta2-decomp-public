#include "battle_context.h"
#include "script_vm.h"
typedef struct { u8 pad[0xc]; void (*wait)(s32); } TaskYieldPrefixView;
extern BattleContext *Battle_GetContext(void);
extern const char gScriptBuiltinPreparePartyMenuUnitAndYieldForeverArgumentFormatStorage[];
extern void Battle_SaveAndHideUnitWindows(TaskYieldPrefixView *, u8 *, u8 *, u8 *, u32 *, u32 *);
extern void EventScript_PreparePartyMenuUnit(s32);
s32 ScriptBuiltin_PreparePartyMenuUnitAndYieldForever(void *vm, u32 functionId)
{
    s32 initialSelectedUnit;
    u32 firstWindowUnit, secondWindowUnit;
    u8 savedSelectionDescriptors[0x10];
    u8 savedCursorMode, savedWindowActivityMask;
    ScriptVm_ReadArguments(vm, gScriptBuiltinPreparePartyMenuUnitAndYieldForeverArgumentFormatStorage, &initialSelectedUnit);
    Battle_SaveAndHideUnitWindows((*(TaskYieldPrefixView * *)&Battle_GetContext()->task), &savedCursorMode, &savedWindowActivityMask, savedSelectionDescriptors, &firstWindowUnit, &secondWindowUnit);
    EventScript_PreparePartyMenuUnit(initialSelectedUnit);
    for (;;) Battle_GetContext()->task->yield(1);
}
