#include "types.h"

typedef struct S { u8 pad[0x80]; s32 f : 1; } S;

s32 MenuWidget_IsGridObjectReady(S *s)
{
    if (s != 0) return s->f;
    return 1;
}
