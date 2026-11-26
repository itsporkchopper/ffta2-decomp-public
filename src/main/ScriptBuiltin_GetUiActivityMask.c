#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_02047abc(void);
s32 ScriptBuiltin_GetUiActivityMask(S *s)
{
    s->f208 = func_02047abc();
    return 2;
}
