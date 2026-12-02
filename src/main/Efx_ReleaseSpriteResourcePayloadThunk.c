#include "types.h"
extern void Efx_ReleaseSpriteResourcePayload(void *spriteResource);
void Efx_ReleaseSpriteResourcePayloadThunk(void *spriteResource) { Efx_ReleaseSpriteResourcePayload(spriteResource); }
