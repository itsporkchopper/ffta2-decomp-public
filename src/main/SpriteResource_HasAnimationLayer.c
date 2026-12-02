#include "sprite_resource.h"
#pragma opt_propagation off
extern s32 SpriteResource_GetAnimationTableStride(u8 *animationTable);
BOOL SpriteResource_HasAnimationLayer(SpriteResourceCache *cache, s32 resourceId, s32 animationId, s32 directionBank, s32 layerIndex)
{
    s32 animationStride = SpriteResource_GetAnimationTableStride(cache->animationTable);
    u8 *tableData = cache->animationTable + 4;
    u8 *entry = tableData + resourceId * animationStride + animationId;
    s32 layerBit = layerIndex + directionBank * 4;
    return (entry[1] & (1 << layerBit)) != 0;
}
