#include "types.h"

typedef struct {
    u8 pad0[0x40];
    s32 firstVertexTextureUFx12, firstVertexTextureVFx12;
    u8 pad48[8];
    s32 thirdVertexTextureUFx12;
} EfxComponentSpriteFrameUvAccessView;
typedef struct {
    u8 pad0[0xb8];
    s32 textureByteOffset, paletteByteOffset;
    u8 textureWidthExponent, textureHeightExponent;
    u8 padc2[2];
    s32 textureFormat;
} U;
#include "efx_element_resource.h"
typedef struct { u8 pad[0xa]; s16 frameIndex; } EfxComponentSequenceFrameIndexView;

extern EfxComponentSequenceFrameIndexView *Efx_GetSpriteSequenceEntryAtTime(void *, s32, s32);
extern EfxComponentSpriteFrameUvAccessView *Efx_GetSpriteFrameByIndex(void *, s32, s32);

void *EfxElementResource_GetComponentTextureData(EfxElementComponentResource *componentResource, EfxComponentTextureDescriptor *textureDescriptorOut, EfxComponentUvMapping *uvMappingOut, s32 playbackPosition) {
    switch (componentResource->kind) {
    case 0:
        return 0;
    case 1: {
        U *u = (U *)componentResource->meshResource;
        if (u == 0) return 0;
        u = *(U **)((u8 *)u + 0x184);
        if (u == 0) return 0;
        u = *(U **)u;
        if (u == 0) return 0;
        textureDescriptorOut->textureByteOffset = u->textureByteOffset;
        textureDescriptorOut->paletteByteOffset = u->paletteByteOffset;
        textureDescriptorOut->textureFormat = u->textureFormat;
        textureDescriptorOut->textureWidthExponent = u->textureWidthExponent;
        textureDescriptorOut->textureHeightExponent = u->textureHeightExponent;
        return u;
    }
    case 2: {
        U *textureResource = (U *)componentResource->textureResource;
        if (textureResource == 0) return 0;
        textureDescriptorOut->textureByteOffset = textureResource->textureByteOffset;
        textureDescriptorOut->paletteByteOffset = textureResource->paletteByteOffset;
        textureDescriptorOut->textureFormat = textureResource->textureFormat;
        textureDescriptorOut->textureWidthExponent = textureResource->textureWidthExponent;
        textureDescriptorOut->textureHeightExponent = textureResource->textureHeightExponent;
        return textureResource;
    }
    case 3: {
        EfxComponentSpriteFrameUvAccessView *spriteFrame;
        if (componentResource->spriteResource == 0) return 0;
        if (componentResource->spriteSequenceResource != 0) {
            EfxComponentSequenceFrameIndexView *sequenceEntry = Efx_GetSpriteSequenceEntryAtTime(componentResource->spriteSequenceResource, playbackPosition, componentResource->loopSprite);
            if (sequenceEntry == 0) return 0;
            playbackPosition = sequenceEntry->frameIndex;
        }
        spriteFrame = Efx_GetSpriteFrameByIndex(componentResource->spriteResource, playbackPosition, componentResource->loopSprite);
        if (spriteFrame == 0) return 0;
        Efx_GetSpriteFrameTextureInfo(componentResource->spriteResource, spriteFrame, textureDescriptorOut);
        uvMappingOut->textureUOffsetFx12 = spriteFrame->firstVertexTextureUFx12;
        uvMappingOut->textureVOffsetFx12 = spriteFrame->firstVertexTextureVFx12;
        uvMappingOut->textureUSpanFx12 = spriteFrame->thirdVertexTextureUFx12 - spriteFrame->firstVertexTextureUFx12;
        return spriteFrame;
    }
    case 4:
        return 0;
    }
    return 0;
}
