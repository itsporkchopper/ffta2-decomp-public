#include "types.h"

typedef struct {
    u8 pad0[0x88];
    u8 componentKind, meshResourceId, textureResourceId, f8b, f8c, spriteResourceId, spriteSequenceResourceId;
    u8 pad8f[9];
    void *meshResource, *textureResource, *fa0, *spriteResource, *spriteSequenceResource;
} EfxComponentReferenceResolutionView;
extern void *Efx_FindResourceNodeByKeyParts(void *, s32, s32);

void EfxElementResource_ResolveComponentReferences(EfxComponentReferenceResolutionView *componentResource) {
    switch (componentResource->componentKind) {
    case 0:
        break;
    case 1:
        componentResource->meshResource = 0;
        if (componentResource->meshResourceId != 0) {
            componentResource->meshResource = Efx_FindResourceNodeByKeyParts(0, 0x54, componentResource->meshResourceId);
        }
        break;
    case 2:
        componentResource->textureResource = 0;
        componentResource->fa0 = 0;
        if (componentResource->textureResourceId != 0) {
            componentResource->textureResource = Efx_FindResourceNodeByKeyParts(0, 0x52, componentResource->textureResourceId);
        }
        if (componentResource->f8b != 0) {
            if (componentResource->f8b & 0x80) {
                componentResource->fa0 = Efx_FindResourceNodeByKeyParts(0, 0x53, componentResource->f8b & 0x7f);
            } else {
                componentResource->fa0 = Efx_FindResourceNodeByKeyParts(0, 0x52, componentResource->f8b);
            }
        }
        break;
    case 3:
        componentResource->spriteResource = 0;
        componentResource->spriteSequenceResource = 0;
        if (componentResource->spriteResourceId != 0) {
            componentResource->spriteResource = Efx_FindResourceNodeByKeyParts(0, 0x50, componentResource->spriteResourceId);
        }
        if (componentResource->spriteSequenceResourceId != 0) {
            componentResource->spriteSequenceResource = Efx_FindResourceNodeByKeyParts(0, 0x51, componentResource->spriteSequenceResourceId);
        }
        break;
    case 4:
        break;
    }
}
