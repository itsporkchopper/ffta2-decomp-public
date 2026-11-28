#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetSharedAttachmentOffsetArgumentFormat[];
extern void EfxTransform_SetSharedAttachmentOffset(u32, s32, s32);
s32 BattleScriptNative_SetSharedAttachmentOffset(void *vm, u32 functionId)
{
    s32 y, z, x;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetSharedAttachmentOffsetArgumentFormat, &x, &y, &z);
    EfxTransform_SetSharedAttachmentOffset(x & 0xff, (s8)y, (s8)z);
    return 2;
}
