#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern u32 SpriteFrame_QueueTextureUpload(u32 a, u32 b);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 a, u32 b);
void SpriteFrame_UploadTextureAndWait(u32 a, u32 b, O *o)
{
    u32 r;
    goto c1;
b1:
    o->cb(1);
c1:
    r = SpriteFrame_QueueTextureUpload(a, b);
    if (r == 0) goto b1;
    do {
        o->cb(1);
    } while (GraphicsTransferQueue_ContainsTransfer(r, b) != 0);
}
