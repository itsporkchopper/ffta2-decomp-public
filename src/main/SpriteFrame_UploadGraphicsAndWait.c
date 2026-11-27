#include "types.h"
typedef struct { u8 pad[0xc]; void (*cb)(s32); } O;
extern u32 SpriteFrame_QueueTextureUpload(u32 a, u32 b);
extern u32 SpriteFrame_QueuePaletteUpload(u32 a, u32 b);
extern s32 GraphicsTransferQueue_ContainsTransfer(u32 a, u32 b);
void SpriteFrame_UploadGraphicsAndWait(u32 a, u32 b, u32 c, O *o)
{
    u32 r, s;
    goto c1;
b1:
    o->cb(1);
c1:
    r = SpriteFrame_QueueTextureUpload(a, b);
    if (r == 0) goto b1;
    goto c2;
b2:
    o->cb(1);
c2:
    s = SpriteFrame_QueuePaletteUpload(a, c);
    if (s == 0) goto b2;
    do {
        o->cb(1);
    } while (GraphicsTransferQueue_ContainsTransfer(r, b) != 0 || GraphicsTransferQueue_ContainsTransfer(s, c) != 0);
}
