#include "types.h"

extern s32 func_0208364c(u32 a, u32 b, u32 c, u32 d);

typedef struct {
    u8 pad[0x10];
    u32 textureAddress;
    u32 textureData;
    u32 textureByteSize;
    u8 pad2[0x36 - 0x1c];
    u16 flags;
} S;

u32 SpriteAnimLayer_QueueTextureUpload(S *layer)
{
    if (layer->textureData == 0) {
        return 0;
    }
    if (func_0208364c(0, layer->textureAddress, layer->textureData, layer->textureByteSize) != 0) {
        return 1;
    }
    layer->flags |= 0x10;
    return 0;
}
