#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinMenuCueArgumentFormat[];
extern void Sound_PlayMenuCue(s32);
s32 ScriptBuiltin_PlayMenuCue(void *vmContext, u32 functionId)
{
    s32 a;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinMenuCueArgumentFormat, &a);
    Sound_PlayMenuCue(a);
    return 2;
}
