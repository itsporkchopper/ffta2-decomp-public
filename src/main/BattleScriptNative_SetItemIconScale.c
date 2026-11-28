#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetItemIconScaleArgumentFormat[];
typedef struct { u8 pad[0x30]; s32 scaleX; s32 scaleY; } T;
s32 BattleScriptNative_SetItemIconScale(void *vm, u32 functionId)
{
    T *instance;
    float scaleX;
    float scaleY;
    float roundedScale;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetItemIconScaleArgumentFormat, &instance, &scaleX, &scaleY);
    if (scaleX > 0.0f) roundedScale = 0.5f + 4096.0f * scaleX; else roundedScale = 4096.0f * scaleX - 0.5f;
    instance->scaleX = (s32)roundedScale;
    if (scaleY > 0.0f) roundedScale = 0.5f + 4096.0f * scaleY; else roundedScale = 4096.0f * scaleY - 0.5f;
    instance->scaleY = (s32)roundedScale;
    return 2;
}
