#include "types.h"
typedef struct { u16 frameId, layoutOffset; } SpriteFrameTableEntry;
typedef struct { u8 pad[0xc]; s16 frameCount; } SpriteFrameResource;
extern SpriteFrameTableEntry *SpriteFrame_GetLayoutData(SpriteFrameResource *);
u32 SpriteFrame_GetLayoutDataSize(SpriteFrameResource *resource)
{
    SpriteFrameTableEntry *frames;
    s32 frameIndex;
    u32 layoutDataSize;
    s32 frameCount;
    frames = SpriteFrame_GetLayoutData(resource);
    frameCount = resource->frameCount;
    frameIndex = 0;
    layoutDataSize = frameCount * 4;
    goto cond;
body:
    layoutDataSize += (*(u32 *)((u8 *)frames + frames[frameIndex].layoutOffset) - 1) * 8 + 0x10;
    frameIndex++;
cond:
    if (frameIndex < frameCount) goto body;
    return layoutDataSize;
}
