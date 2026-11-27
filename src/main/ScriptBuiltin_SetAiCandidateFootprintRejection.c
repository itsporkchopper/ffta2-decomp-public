#include "types.h"
extern const char data_0211d414[];
extern void *data_02131168;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern void func_020c8484(void *, s32, s32);
s32 ScriptBuiltin_SetAiCandidateFootprintRejection(void *s)
{
    s32 a, b;
    ScriptVm_ReadArguments(s, data_0211d414, &a, &b);
    func_020c8484(data_02131168, a, b);
    return 2;
}
