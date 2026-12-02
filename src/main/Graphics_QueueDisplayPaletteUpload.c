#include "types.h"
typedef struct { u16 a, b, paletteOffsetBlocks16, paletteSizeBlocks16; } DisplayResourceHeader;
extern void TransferQueue_Push(u32 a, u32 b, void *c, u32 d);
void *Graphics_QueueDisplayPaletteUpload(DisplayResourceHeader *entryResource)
{
    u32 destination;
    u8 *sourceBuffer = (u8 *)entryResource + entryResource->paletteOffsetBlocks16 * 16;
    TransferQueue_Push(1, destination, sourceBuffer, entryResource->paletteSizeBlocks16 << 4);
    return sourceBuffer;
}
