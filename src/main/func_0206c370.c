#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_020add1c(void);
s32 func_0206c370(S *s)
{
    s->f208 = func_020add1c();
    return 2;
}
