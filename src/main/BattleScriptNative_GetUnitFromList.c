#include "types.h"
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern const char data_0211de00[];
typedef struct S { u8 pad0[0x208]; s32 result; u8 pad1[0xc4]; u8 *context; } S;
typedef struct T { u8 pad[0x114]; u16 unitCount; u8 pad2[0xe]; s32 *units; } T;
s32 BattleScriptNative_GetUnitFromList(S *vm)
{
    s32 index;
    T *context = (T *)vm->context;
    ScriptVm_ReadArguments(vm, data_0211de00, &index);
    if (index >= context->unitCount) vm->result = 0; else vm->result = context->units[index];
    return 2;
}
