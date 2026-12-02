#include "efx_resource_node.h"

u8 *Efx_ReadResourcePayloadByKind(EfxResourceNode *resourceNode, u8 *payloadCursor)
{
    switch (resourceNode->key.resourceKind) {
    case 0x54:
        payloadCursor = Efx_ReadMeshResourcePayload((struct EfxMeshPayloadAccessView *)resourceNode, payloadCursor);
        break;
    case 0x52:
        payloadCursor = Efx_ReadTextureResourcePayload((struct EfxTexturePayloadAccessView *)resourceNode, (s8 *)payloadCursor);
        break;
    case 0x50:
        payloadCursor = Efx_ReadSpriteResourcePayload((struct EfxSpritePayloadReadView *)resourceNode, payloadCursor);
        break;
    case 0x51:
        payloadCursor = Efx_ReadSpriteSequenceResourcePayload((struct EfxSpriteSequenceResource *)resourceNode, payloadCursor);
        break;
    case 0x5b:
        payloadCursor = Color_ReadTransferResourcePayload((struct TransferResourceDescriptor *)resourceNode, payloadCursor);
        break;
    case 0x5c:
        payloadCursor = Efx_ReadOamSpriteResourcePayload((struct EfxOamSpriteResourcePayloadView *)resourceNode, payloadCursor);
        break;
    case 0x5d:
        payloadCursor = Efx_ReadBg3ResourcePayload((struct EfxBg3PayloadReadView *)resourceNode, payloadCursor);
        break;
    default: break;
    }
    return payloadCursor;
}
