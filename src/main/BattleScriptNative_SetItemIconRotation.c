#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char gBattleScriptNativeSetItemIconRotationArgumentFormat[];
typedef struct { u8 pad[0x2c]; u32 rotation; } T;
s32 BattleScriptNative_SetItemIconRotation(void *vm, u32 functionId)
{
    s32 rotation;
    T *instance;
    ScriptVm_ReadArguments(vm, gBattleScriptNativeSetItemIconRotationArgumentFormat, &instance, &rotation);
    instance->rotation = (u16)rotation;
    return 2;
}
