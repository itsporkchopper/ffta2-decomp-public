#include "efx_resource_node.h"
#include "types.h"

#include "efx_element.h"

void EfxElementResource_ResolveComponentReferences(EfxElementComponentResource *componentResource) {
    switch (componentResource->kind) {
    case 0:
        break;
    case 1:
        componentResource->meshResource = 0;
        if (componentResource->meshNumber != 0) {
            componentResource->meshResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x54, componentResource->meshNumber);
        }
        break;
    case 2:
        componentResource->textureResource = 0;
        componentResource->secondTextureResource = 0;
        if (componentResource->textureNumber != 0) {
            componentResource->textureResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x52, componentResource->textureNumber);
        }
        if (componentResource->secondTextureNumber != 0) {
            if (componentResource->secondTextureNumber & 0x80) {
                componentResource->secondTextureResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x53, componentResource->secondTextureNumber & 0x7f);
            } else {
                componentResource->secondTextureResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x52, componentResource->secondTextureNumber);
            }
        }
        break;
    case 3:
        componentResource->spriteResource = 0;
        componentResource->spriteSequenceResource = 0;
        if (componentResource->spriteNumber != 0) {
            componentResource->spriteResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x50, componentResource->spriteNumber);
        }
        if (componentResource->spriteSequenceNumber != 0) {
            componentResource->spriteSequenceResource = (u8 *)Efx_FindResourceNodeByKeyParts(0, 0x51, componentResource->spriteSequenceNumber);
        }
        break;
    case 4:
        break;
    }
}
