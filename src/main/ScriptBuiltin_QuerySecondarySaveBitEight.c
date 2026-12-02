#include "script_vm_native.h"
#include "save_data.h"
#include "script_vm.h"
extern SaveSecondaryBlock *SaveData_GetSecondaryBlockThunk(void);
s32 ScriptBuiltin_QuerySecondarySaveBitEight(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = SaveData_GetSecondaryBlockThunk()->controlFlags.unitPresentationRecorded;
    return 2;
}
