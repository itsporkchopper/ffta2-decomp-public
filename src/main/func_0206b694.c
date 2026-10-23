#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_02091934(void);
s32 func_0206b694(S *s)
{
    s->f208 = func_02091934();
    return 2;
}
