#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptReleaseDropItemInstanceArgumentFormat[];
extern void DropItemRenderer_ReleaseInstance(void *, s32);
typedef struct { u8 pad[0x128]; u8 f128[1]; } BattleScriptContextAccess;
typedef struct { u8 pad[0x2d0]; BattleScriptContextAccess *context; } BattleScriptVmAccess;
s32 BattleScriptNative_ReleaseDropItemInstance(void *vmContext, u32 functionId)
{
    BattleScriptVmAccess *vmView = vmContext;
    s32 a;
    BattleScriptContextAccess *context = vmView->context;
    ScriptVm_ReadArguments(vmView, gBattleScriptReleaseDropItemInstanceArgumentFormat, &a);
    DropItemRenderer_ReleaseInstance(context->f128, a);
    return 2;
}
