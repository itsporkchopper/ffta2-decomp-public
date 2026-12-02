#include "types.h"
#include "script_vm.h"
extern s32 Battle_GetContext(void);
extern s32 Battle_CountUnitMatches(s32, s32, s32, s32);
s32 ScriptBuiltin_CountUnitMatchesWithFixedFilter(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    vmView->intResult = (u8)Battle_CountUnitMatches(1, 0, 0, 0);
    return 2;
}
