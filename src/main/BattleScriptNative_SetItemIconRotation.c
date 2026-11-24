#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211ddb4[];
typedef struct { u8 pad[0x2c]; u32 rotation; } T;
s32 BattleScriptNative_SetItemIconRotation(void *vm)
{
    s32 rotation;
    T *instance;
    ScriptVm_ReadArguments(vm, data_0211ddb4, &instance, &rotation);
    instance->rotation = (u16)rotation;
    return 2;
}
