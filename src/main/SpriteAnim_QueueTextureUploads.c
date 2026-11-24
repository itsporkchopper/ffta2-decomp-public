#include "types.h"

extern s32 SpriteAnimLayer_QueueTextureUpload(void *p);

typedef struct {
    u8 b[0x44];
} E;

#pragma opt_strength_reduction off
u32 SpriteAnim_QueueTextureUploads(u8 *o)
{
    s32 i = 0;
    u32 r = 1;
    goto c;
b:
    if (SpriteAnimLayer_QueueTextureUpload(&((E *)(o + 0x30))[i]) != 0) {
        r = 0;
    }
    i++;
c:
    if (i < *(s16 *)(o + 0x140)) goto b;
    return r;
}
