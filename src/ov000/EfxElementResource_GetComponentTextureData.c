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
typedef struct {
    s32 textureByteOffset, paletteByteOffset;
    u8 textureFormat, textureWidthExponent, textureHeightExponent;
} EfxComponentTextureDescriptor;
typedef struct {
    u8 pad0[0x88];
    u8 componentKind;
    u8 pad89[9];
    u16 lo:6;
    u16 loopPlayback:1;
    u16 pad92:9;
    u8 pad94[4];
    U *meshResource;
    U *textureResource;
    u8 pad_a0[4];
    void *spriteResource;
    void *spriteSequenceResource;
} EfxComponentTextureSelectionView;
typedef struct { s32 textureUOffsetFx12, textureVOffsetFx12, textureUSpanFx12; } EfxComponentUvMappingPrefix;
typedef struct { u8 pad[0xa]; s16 frameIndex; } EfxComponentSequenceFrameIndexView;

extern EfxComponentSequenceFrameIndexView *Efx_GetSpriteSequenceEntryAtTime(void *, s32, s32);
extern EfxComponentSpriteFrameUvAccessView *Efx_GetSpriteFrameByIndex(void *, s32, s32);
extern void Efx_GetSpriteFrameTextureInfo(void *, EfxComponentSpriteFrameUvAccessView *, void *);

void *EfxElementResource_GetComponentTextureData(EfxComponentTextureSelectionView *componentResource, EfxComponentTextureDescriptor *textureDescriptorOut, EfxComponentUvMappingPrefix *uvMappingOut, s32 playbackPosition) {
    switch (componentResource->componentKind) {
    case 0:
        return 0;
    case 1: {
        U *u = componentResource->meshResource;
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
        U *textureResource = componentResource->textureResource;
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
            EfxComponentSequenceFrameIndexView *sequenceEntry = Efx_GetSpriteSequenceEntryAtTime(componentResource->spriteSequenceResource, playbackPosition, componentResource->loopPlayback);
            if (sequenceEntry == 0) return 0;
            playbackPosition = sequenceEntry->frameIndex;
        }
        spriteFrame = Efx_GetSpriteFrameByIndex(componentResource->spriteResource, playbackPosition, componentResource->loopPlayback);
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
