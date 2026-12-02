#include "menu_graphics_unit_strip_transition.h"
#include "types.h"
#include "script_vm.h"
extern const char gBattleScriptNativeStartSingleUnitStripTransitionArgumentFormat[];
s32 BattleScriptNative_StartSingleUnitStripTransition(void *vm, u32 functionId)
{
    s32 unitAddress;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeStartSingleUnitStripTransitionArgumentFormat, &unitAddress);
    MenuGraphics_StartUnitStripUnitListTransition((u32 *)&unitAddress, 1, 1);
    return 2;
}
