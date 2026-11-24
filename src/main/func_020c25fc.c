#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);

extern const char data_0211d4a4[];
extern void *data_02131168;
extern void func_020c9968(void *, s32);
s32 func_020c25fc(S *s)
{
    s32 a;
    ScriptVm_ReadArguments(s, data_0211d4a4, &a);
    func_020c9968(data_02131168, a);
    return 2;
}
