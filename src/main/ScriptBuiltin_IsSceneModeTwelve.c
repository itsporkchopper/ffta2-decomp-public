#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_02089508(void);
s32 ScriptBuiltin_IsSceneModeTwelve(S *s)
{
    s->f208 = (func_02089508() == 0xc) ? 1 : 0;
    return 2;
}
