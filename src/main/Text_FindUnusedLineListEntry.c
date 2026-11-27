#include "types.h"

typedef struct {
    u32 f0;
    u32 f4;
} T;

void *Text_FindUnusedLineListEntry(T *t)
{
    u32 i = 0;
    goto cond;
body:
    {
        u32 *p = (u32 *)((u8 *)t + i * 0x38);
        if (p[5] == 0) {
            return (u8 *)t + 0xc + i * 0x38;
        }
    }
    i = (u16)(i + 1);
cond:
    if (i < ((volatile T *)t)->f4) goto body;
    return 0;
}
