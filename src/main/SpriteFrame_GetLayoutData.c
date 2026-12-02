#include "types.h"
typedef struct { u8 pad[8]; u16 layoutOffsetBlocks16; } SpriteFrameResource;
SpriteFrameResource *SpriteFrame_GetLayoutData(SpriteFrameResource *resource)
{
    return (SpriteFrameResource *)((u8 *)resource + resource->layoutOffsetBlocks16 * 16);
}
