#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_020668b8(void);
s32 func_0206b6d4(S *s)
{
    s->f208 = func_020668b8();
    return 2;
}
