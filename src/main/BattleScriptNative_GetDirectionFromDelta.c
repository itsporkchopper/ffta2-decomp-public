#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptGetDirectionFromDeltaArgumentFormat[];
extern u32 Dir_FromDelta(s32, s32);
typedef struct { u8 pad[0x208]; u32 result; } BattleScriptVmAccess;
s32 BattleScriptNative_GetDirectionFromDelta(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 a, b;
    ScriptVm_ReadArguments(vmView, gBattleScriptGetDirectionFromDeltaArgumentFormat, &a, &b);
    vmView->result = Dir_FromDelta((s8)a, (s8)b);
    return 2;
}
