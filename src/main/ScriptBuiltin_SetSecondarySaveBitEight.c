#include "script_vm_native.h"
#include "save_data.h"
#include "script_vm.h"
extern const char gScriptBuiltinSetSecondarySaveBitEightArgumentFormatStorage[];
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
s32 ScriptBuiltin_SetSecondarySaveBitEight(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 value;
    SaveSecondaryBlock *secondaryBlock = SaveData_GetSecondaryBlockThunk();
    if (vmView->restrictedMode != 0) *(s32 *)0 = 1;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSetSecondarySaveBitEightArgumentFormatStorage, &value);
    secondaryBlock->controlFlags.unitPresentationRecorded = value;
    return 2;
}
