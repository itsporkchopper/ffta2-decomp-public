#include "types.h"
typedef struct { u8 pad[0x208]; s32 f208; } S;
extern s32 func_ov007_02135730(void);
s32 func_0206b7e4(S *s)
{
    s->f208 = func_ov007_02135730();
    return 2;
}
