#include "types.h"

extern void Efx_ReleaseOamSpriteResourcePayload(void *s);

void Efx_ReleaseOamSpriteResourcePayloadThunk(void *s)
{
    Efx_ReleaseOamSpriteResourcePayload(s);
}
