#include "types.h"
typedef struct { u8 pad[0x20c]; s32 floatResultBits; } S;
extern const char data_0211bffc[];
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 _fsqrt(s32);
s32 ScriptBuiltin_GetSquareRoot(S *vm)
{
    s32 valueBits;
    ScriptVm_ReadArguments(vm, data_0211bffc, &valueBits);
    vm->floatResultBits = _fsqrt(valueBits);
    return 2;
}
