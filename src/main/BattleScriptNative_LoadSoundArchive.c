#include "script_vm.h"
extern const char gBattleScriptNativeLoadSoundArchiveArgumentFormat[];
extern s32 SndPlayer_LoadArchiveAuto(s32);
extern s32 SndPlayer_FinishArchiveLoad(s32);
typedef struct V { u8 pad[0xc]; void (*yield)(s32); } V;
s32 BattleScriptNative_LoadSoundArchive(void *vmContext, u32 functionId)
{
    ScriptVm *vmView = vmContext;
    V **clientContext = (V **)vmView->clientContext;
    s32 archivePath, player;
    ScriptVm_ReadArguments(vmView, gBattleScriptNativeLoadSoundArchiveArgumentFormat, &archivePath);
    player = SndPlayer_LoadArchiveAuto(archivePath);
    goto c;
b:
    (*clientContext)->yield(1);
c:
    if (SndPlayer_FinishArchiveLoad(player) == 0) goto b;
    vmView->intResult = player;
    return 2;
}
