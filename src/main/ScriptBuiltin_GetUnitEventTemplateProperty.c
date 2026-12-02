#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinGetUnitEventTemplatePropertyArgumentFormat[];
extern s32 Unit_GetEventTemplateProperty(s32, s32);
s32 ScriptBuiltin_GetUnitEventTemplateProperty(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    s32 b, a;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinGetUnitEventTemplatePropertyArgumentFormat, &a, &b);
    switch (b) {
    case 0: b = 0; break;
    case 1: b = 1; break;
    case 2: b = 2; break;
    case 3: b = 3; break;
    case 4: b = 4; break;
    case 5: b = 5; break;
    case 6: b = 6; break;
    case 7: b = 7; break;
    case 8: b = 8; break;
    case 9: b = 9; break;
    default: b = 0; break;
    }
    vmView->intResult = Unit_GetEventTemplateProperty(a, b);
    return 2;
}
