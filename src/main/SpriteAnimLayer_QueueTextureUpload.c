#include "sprite_resource.h"

extern s32 TransferQueue_PushPriority(u32 a, u32 b, u32 c, u32 d);

u32 SpriteAnimLayer_QueueTextureUpload(SpriteAnimationLayer *layer)
{
    if (layer->textureSource == 0) {
        return 0;
    }
    if (TransferQueue_PushPriority(0, layer->textureAddress, layer->textureSource, layer->textureByteCount) != 0) {
        return 1;
    }
    layer->layerFlags |= SPRITE_ANIMATION_LAYER_FLAG_UPLOAD_PENDING;
    return 0;
}
