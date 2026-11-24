#include "types.h"

typedef struct {
    u8 pad[0x144];
    u32 flags;
    u8 pad2[0x154 - 0x148];
} E;

#pragma opt_strength_reduction off
E *SpriteAnim_FindFree(E *animations)
{
    u32 i = 0;
    goto c;
b:
    if ((animations[i].flags & 0x8000) == 0) {
        return &animations[i];
    }
    i++;
c:
    if (i < 0x48) goto b;
    return 0;
}
