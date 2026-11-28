#include "types.h"
extern u32 gEfxTextureResourceHeapId;

void Efx_SetTextureResourceHeapId(u32 textureResourceHeapId) {
    gEfxTextureResourceHeapId = textureResourceHeapId;
}
