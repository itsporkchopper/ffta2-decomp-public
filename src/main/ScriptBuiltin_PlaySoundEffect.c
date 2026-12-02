#include "script_vm_native.h"
#include "types.h"
#include "script_vm.h"
extern const char gScriptBuiltinSoundEfxArgumentFormat[];
extern void Sound_PlayMenuEffect(s32);
extern void Sound_PlayBattleEffect(s32);
s32 ScriptBuiltin_PlaySoundEffect(void *vmContext, u32 functionId)
{
    s32 a, b;
    ScriptVm_ReadArguments(vmContext, gScriptBuiltinSoundEfxArgumentFormat, &a, &b);
    switch (a) {
    case 0: Sound_PlayMenuEffect(b); break;
    case 1: Sound_PlayBattleEffect(b); break;
    }
    return 2;
}
