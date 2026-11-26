#include "types.h"

typedef struct S { u8 pad[0x80]; s32 f0 : 1; s32 f1 : 1; s32 f2 : 1; s32 f3 : 1; } S;

s32 MenuWidget_GetGridObjectCloseFlag(S *s)
{
    if (s != 0) return s->f3;
    return 1;
}
