#include "types.h"

extern s32 SpriteAnimLayer_QueueTextureUpload(void *layer);

typedef struct {
    u8 b[0x44];
} E;

#pragma opt_strength_reduction off
u32 SpriteAnim_QueueTextureUploads(u8 *animation)
{
    s32 layerIndex = 0;
    u32 allLayerUploadResultsZero = 1;
    goto c;
b:
    if (SpriteAnimLayer_QueueTextureUpload(&((E *)(animation + 0x30))[layerIndex]) != 0) {
        allLayerUploadResultsZero = 0;
    }
    layerIndex++;
c:
    if (layerIndex < *(s16 *)(animation + 0x140)) goto b;
    return allLayerUploadResultsZero;
}
