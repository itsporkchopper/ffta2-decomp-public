#include "types.h"
typedef struct { u8 pad[8]; u16 layoutOffsetBlocks16; } H;
H *SpriteFrame_GetLayoutData(H *resource)
{
    return (H *)((u8 *)resource + resource->layoutOffsetBlocks16 * 16);
}
