#include "types.h"
#pragma opt_propagation off
typedef struct {
    u8 pad[0x3dd4];
    u8 *animationTable;
} C;
extern s32 SpriteResource_GetAnimationTableStride(u8 *p);
BOOL SpriteResource_HasAnimationLayer(C *cache, s32 resourceId, s32 animationId, s32 directionBank, s32 layerIndex)
{
    s32 animationStride = SpriteResource_GetAnimationTableStride(cache->animationTable);
    u8 *tableData = cache->animationTable + 4;
    u8 *entry = tableData + resourceId * animationStride + animationId;
    s32 layerBit = layerIndex + directionBank * 4;
    return (entry[1] & (1 << layerBit)) != 0;
}
