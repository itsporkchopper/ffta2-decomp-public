#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_0206f02c(void);
s32 func_0206b6ac(S *s)
{
    s->f208 = func_0206f02c();
    return 2;
}
