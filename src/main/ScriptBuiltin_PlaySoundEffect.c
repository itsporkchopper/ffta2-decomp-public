#include "script_vm_native.h"
#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gScriptBuiltinSoundEfxArgumentFormat[];
extern void Sound_PlayMenuEffect(s32);
extern void Sound_PlayBattleEffect(s32);
s32 ScriptBuiltin_PlaySoundEffect(void *vmContext, u32 functionId)
{
    S *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gScriptBuiltinSoundEfxArgumentFormat, &a, &b);
    switch (a) {
    case 0: Sound_PlayMenuEffect(b); break;
    case 1: Sound_PlayBattleEffect(b); break;
    }
    return 2;
}
