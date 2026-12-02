#include "efx_transform_attachment.h"
#include "script_vm.h"
extern const char gBattleScriptNativeSetSharedAttachmentOffsetArgumentFormat[];
s32 BattleScriptNative_SetSharedAttachmentOffset(void *vm, u32 functionId)
{
    s32 y, z, x;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetSharedAttachmentOffsetArgumentFormat, &x, &y, &z);
    EfxTransform_SetSharedAttachmentOffset(x & 0xff, (s8)y, (s8)z);
    return 2;
}
