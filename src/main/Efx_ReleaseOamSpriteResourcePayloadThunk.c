#include "types.h"

extern void Efx_ReleaseOamSpriteResourcePayload(void *resource);

void Efx_ReleaseOamSpriteResourcePayloadThunk(void *resource)
{
    Efx_ReleaseOamSpriteResourcePayload(resource);
}
