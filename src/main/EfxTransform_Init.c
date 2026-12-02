#include "efx_transform_attachment.h"

extern void MI_CpuFill8(void *destination, u32 value, u32 byteCount);

void EfxTransform_Init(EfxTransformAttachmentState *transform, u8 attachmentTileX, u8 attachmentTileY)
{
    MI_CpuFill8(transform, 0, 0xfc);
    transform->attachmentTileX = attachmentTileX;
    transform->attachmentTileY = attachmentTileY;
}
