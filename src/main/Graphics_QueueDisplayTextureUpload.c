#include "types.h"
typedef struct { u16 textureOffsetBlocks16, textureSizeBlocks16, c, d; } DisplayResourceHeader;
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void *Graphics_QueueDisplayTextureUpload(DisplayResourceHeader *entryResource)
{
    u32 destination;
    u8 *sourceBuffer = (u8 *)entryResource + entryResource->textureOffsetBlocks16 * 16;
    TransferQueue_Push(0, destination, sourceBuffer, entryResource->textureSizeBlocks16 << 4);
    return sourceBuffer;
}
