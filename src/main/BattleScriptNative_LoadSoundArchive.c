#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeLoadSoundArchiveArgumentFormat[];
extern s32 SndPlayer_LoadArchiveAuto(s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
typedef struct V { u8 pad[0xc]; void (*f)(s32); } V;
s32 BattleScriptNative_LoadSoundArchive(void *vmContext, u32 functionId)
{
    u8 *vmView = vmContext;
    V **t = *(V ***)(vmView + 0x2d0);
    s32 a, r;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeLoadSoundArchiveArgumentFormat, &a);
    r = SndPlayer_LoadArchiveAuto(a);
    goto c;
b:
    (*t)->f(1);
c:
    if (SndPlayer_FinishArchiveLoad(r) == 0) goto b;
    *(s32 *)(vmView + 0x208) = r;
    return 2;
}
