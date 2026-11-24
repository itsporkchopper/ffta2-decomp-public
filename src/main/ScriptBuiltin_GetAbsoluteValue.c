#include "types.h"
typedef struct { u8 pad[0x208]; s32 intResult; } S;
extern const char data_0211bff8[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 abs(s32);
s32 ScriptBuiltin_GetAbsoluteValue(S *vm)
{
    s32 value;
    ScriptVm_ReadArguments(vm, data_0211bff8, &value);
    vm->intResult = abs(value);
    return 2;
}
