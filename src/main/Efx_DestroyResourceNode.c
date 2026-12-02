#include "efx_resource_node.h"

extern void Efx_ReleaseMeshResourcePayloadThunk(EfxResourceNode *);
extern void Efx_ReleaseTextureResourcePayloadThunk(EfxResourceNode *);
extern void Efx_ReleaseSpriteResourcePayloadThunk(EfxResourceNode *);
struct EfxSpriteSequenceReleaseView;
extern void Efx_ReleaseSpriteSequenceResourcePayloadThunk(struct EfxSpriteSequenceReleaseView *);
extern void Color_ReleaseTransferResourcePayloadThunk(EfxResourceNode *);
extern void Efx_ReleaseOamSpriteResourcePayloadThunk(EfxResourceNode *);
extern void Efx_ClearBg3Resource(EfxResourceNode *);
extern void Mem_FreeAny(EfxResourceNode *);

void Efx_DestroyResourceNode(EfxResourceNode *resourceNode)
{
    switch (resourceNode->key.resourceKind) {
    case 0x54: Efx_ReleaseMeshResourcePayloadThunk(resourceNode); break;
    case 0x52: Efx_ReleaseTextureResourcePayloadThunk(resourceNode); break;
    case 0x50: Efx_ReleaseSpriteResourcePayloadThunk(resourceNode); break;
    case 0x51: Efx_ReleaseSpriteSequenceResourcePayloadThunk((struct EfxSpriteSequenceReleaseView *)resourceNode); break;
    case 0x5b: Color_ReleaseTransferResourcePayloadThunk(resourceNode); break;
    case 0x5c: Efx_ReleaseOamSpriteResourcePayloadThunk(resourceNode); break;
    case 0x5d: Efx_ClearBg3Resource(resourceNode); break;
    case 0x53: case 0x55: case 0x57: case 0x5a: break;
    default: return;
    }
    Mem_FreeAny(resourceNode);
}
