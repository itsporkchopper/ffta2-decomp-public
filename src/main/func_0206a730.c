#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
extern void func_020e0bc8(s32);
s32 func_0206a730(S *s)
{
    func_020e0bc8(0);
    func_020e0bc8(1);
    return 2;
}
