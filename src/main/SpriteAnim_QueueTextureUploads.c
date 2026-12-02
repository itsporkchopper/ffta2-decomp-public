#include "sprite_resource.h"

extern u32 SpriteAnimLayer_QueueTextureUpload(SpriteAnimationLayer *layer);

#pragma opt_strength_reduction off
u32 SpriteAnim_QueueTextureUploads(SpriteAnimation *animation)
{
    s32 layerIndex = 0;
    u32 allLayerUploadResultsZero = 1;
    goto c;
b:
    if (SpriteAnimLayer_QueueTextureUpload(&animation->layers[layerIndex]) != 0) {
        allLayerUploadResultsZero = 0;
    }
    layerIndex++;
c:
    if (layerIndex < animation->layerCount) goto b;
    return allLayerUploadResultsZero;
}
