#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern void ScriptVm_ReadArguments(void *, const char *, ...);
extern s32 Battle_GetContext(void);
s32 func_0206a8ec(S *s)
{
    s->f208 = 0;
    return 2;
}
