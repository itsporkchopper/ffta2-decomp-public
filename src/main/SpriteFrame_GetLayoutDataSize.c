#include "types.h"
typedef struct { u16 frameId, layoutOffset; } E;
typedef struct { u8 pad[0xc]; s16 frameCount; } H;
extern E *SpriteFrame_GetLayoutData(H *);
u32 SpriteFrame_GetLayoutDataSize(H *resource)
{
    E *frames;
    s32 i;
    u32 layoutDataSize;
    s32 frameCount;
    frames = SpriteFrame_GetLayoutData(resource);
    frameCount = resource->frameCount;
    i = 0;
    layoutDataSize = frameCount * 4;
    goto cond;
body:
    layoutDataSize += (*(u32 *)((u8 *)frames + frames[i].layoutOffset) - 1) * 8 + 0x10;
    i++;
cond:
    if (i < frameCount) goto body;
    return layoutDataSize;
}
