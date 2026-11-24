#include "types.h"

extern void SND_SetPlayerChannelPriority(u32 a, u32 b);

void func_0201b518(u8 **p, u32 b)
{
    if (((void *volatile *)p)[0] == 0) {
        return;
    }
    SND_SetPlayerChannelPriority(p[0][0x3c], b);
}
