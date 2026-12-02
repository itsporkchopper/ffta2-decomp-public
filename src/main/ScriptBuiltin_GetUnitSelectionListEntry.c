#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern const char gScriptBuiltinGetUnitSelectionListEntryArgumentFormat[];
extern s32 MenuGraphics_GetUnitStripUnitByWrappedIndex(s32);
s32 ScriptBuiltin_GetUnitSelectionListEntry(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetUnitSelectionListEntryArgumentFormat, &a);
    vmView->intResult = MenuGraphics_GetUnitStripUnitByWrappedIndex((u8)a);
    return 2;
}
