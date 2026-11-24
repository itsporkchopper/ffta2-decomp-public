#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; u8 pad2[0xc8]; s32 f2d4; u8 f2d8; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 func_02091bfc(void);
s32 func_0203bb38(S *s)
{
    s->f208 = func_02091bfc();
    return 2;
}
