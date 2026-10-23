#include "types.h"
typedef struct { u8 p0[8]; u32 n; u8 p1[4]; u8 e[1]; } S;
void *func_0204926c(S *s)
{
    s32 i = 0;
    while (s->n != 0) {
        if (*(u32 *)((u8 *)s + i * 0x18 + 0x24) == 0)
            return (u8 *)s + 0x10 + i * 0x18;
        i++;
    }
    return 0;
}
