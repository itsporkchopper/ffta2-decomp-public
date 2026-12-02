#include "types.h"
#pragma opt_strength_reduction off

typedef struct TextureLoadDescriptor { u8 type; u8 allocationHeapId; u16 pad; u32 textureName; } TextureLoadDescriptor;
typedef struct Q { u8 a; u8 b; u16 pad; u32 v; } Q;

extern s32 UiResource_CopyTextureNamePointers(u32 resourceData, u32 *buf, u32 n);
extern u32 ResourceLoad_StartWithPayload(TextureLoadDescriptor *descriptors, u32 n, u32 receiver, u32 payload);

u32 ResourceLoad_StartReferencedTextures(u32 resourceData, u32 receiver)
{
    TextureLoadDescriptor descriptors[20];
    u32 textureNames[20];
    s32 textureNameCount;
    s32 i;
    if (resourceData == 0) return 0;
    textureNameCount = UiResource_CopyTextureNamePointers(resourceData, textureNames, 0x14);
    if (textureNameCount == 0) return 0;
    i = 0;
    goto cond;
body:
    *(u8 *)((u8 *)descriptors + i * 8) = 2;
    *(u8 *)((u8 *)descriptors + 1 + i * 8) = 0xff;
    *(u32 *)((u8 *)descriptors + 4 + i * 8) = textureNames[i];
    i++;
cond:
    if (i < textureNameCount) goto body;
    return ResourceLoad_StartWithPayload(descriptors, textureNameCount, receiver, resourceData);
}
