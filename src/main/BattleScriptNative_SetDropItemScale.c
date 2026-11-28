#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptSetDropItemScaleArgumentFormat[];
typedef struct { u8 pad[0x24]; s32 scaleX; s32 scaleY; } DropItemInstanceAccess;
s32 BattleScriptNative_SetDropItemScale(void *vm, u32 functionId)
{
    DropItemInstanceAccess *instance;
    float scaleX;
    float scaleY;
    float roundedScale;
    ScriptVm_ReadArguments(vm, gBattleScriptSetDropItemScaleArgumentFormat, &instance, &scaleX, &scaleY);
    if (scaleX > 0.0f) roundedScale = 0.5f + 4096.0f * scaleX; else roundedScale = 4096.0f * scaleX - 0.5f;
    instance->scaleX = (s32)roundedScale;
    if (scaleY > 0.0f) roundedScale = 0.5f + 4096.0f * scaleY; else roundedScale = 4096.0f * scaleY - 0.5f;
    instance->scaleY = (s32)roundedScale;
    return 2;
}
