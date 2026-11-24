#include "types.h"
#pragma opt_propagation off
typedef struct { u16 resourceId, animationId; u8 pad[0x40]; } E;

void SpriteAnim_GetLayerResourceIds(u8 *anim, s32 layerIndex, u16 *resourceIdOut, u16 *animationIdOut)
{
    E *layerOverrides = (E *)(anim + 0x5c);
    u16 resourceId = layerOverrides[layerIndex].resourceId;
    if (resourceId == 0xffff) {
        *resourceIdOut = *(u16 *)(anim + 0x148);
        *animationIdOut = *(u16 *)(anim + 0x14a);
        return;
    }
    *resourceIdOut = resourceId;
    *animationIdOut = ((E *)(anim + 0x5c))[layerIndex].animationId;
}
