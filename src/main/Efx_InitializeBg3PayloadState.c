#include "types.h"

typedef struct EfxBg3PayloadKeyRecord { s16 resourceKeyId; s8 resourceKind; s8 resourceId; } EfxBg3PayloadKeyRecord;
typedef struct EfxBg3PayloadInitializationView { u32 nextResourceAddress, previousResourceAddress, f8; s16 resourceKeyId; s8 resourceKind; s8 resourceId; u8 pad[0x10]; u32 sourcePaletteAddress, modulatedPaletteAddress, palettedScreenDataAddress, screenDataAddress; } EfxBg3PayloadInitializationView;
extern void Efx_ReleaseBg3PayloadBuffers(EfxBg3PayloadInitializationView *payloadState);

void Efx_InitializeBg3PayloadState(EfxBg3PayloadInitializationView *payloadState, EfxBg3PayloadKeyRecord *resourceKey)
{
    payloadState->nextResourceAddress = 0;
    payloadState->previousResourceAddress = 0;
    payloadState->f8 = 0;
    payloadState->resourceKeyId = resourceKey->resourceKeyId;
    payloadState->resourceKind = resourceKey->resourceKind;
    payloadState->resourceId = resourceKey->resourceId;
    payloadState->sourcePaletteAddress = 0;
    payloadState->modulatedPaletteAddress = 0;
    payloadState->palettedScreenDataAddress = 0;
    payloadState->screenDataAddress = 0;
    Efx_ReleaseBg3PayloadBuffers(payloadState);
}
