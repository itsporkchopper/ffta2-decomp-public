#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de74[];
extern void EfxTransform_SetSharedAttachmentOffset(u32, s32, s32);
s32 BattleScriptNative_SetSharedAttachmentOffset(void *s)
{
    s32 y, z, x;
    ScriptVm_ReadArguments(s, data_0211de74, &x, &y, &z);
    EfxTransform_SetSharedAttachmentOffset(x & 0xff, (s8)y, (s8)z);
    return 2;
}
