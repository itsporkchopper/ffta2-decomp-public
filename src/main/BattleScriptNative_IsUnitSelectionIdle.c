#include "script_vm.h"
extern s32 MenuGraphics_GetUnitStripState(void);
s32 BattleScriptNative_IsUnitSelectionIdle(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    if (MenuGraphics_GetUnitStripState() == 1 || MenuGraphics_GetUnitStripState() == 0) vmView->intResult = 1;
    else vmView->intResult = 0;
    return 2;
}
