#include "types.h"
extern u32 gEfxTextureResourceHeapId;

void Efx_ResetTextureResourceHeapSelection(void) {
    gEfxTextureResourceHeapId = 1;
}
