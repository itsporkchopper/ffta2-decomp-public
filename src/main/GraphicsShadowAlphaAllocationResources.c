#include "types.h"

typedef struct {
    const char *path;
    u32 (*allocate)(u32 sizeBytes);
    u32 allocationKind;
} ShadowAlphaAllocationResource;

typedef char ShadowAlphaAllocationResourceSizeCheck[(sizeof(ShadowAlphaAllocationResource) == 12) ? 1 : -1];

extern const char gGraphicsShadowAlphaTexturePath[];
extern const char gGraphicsShadowAlphaPalettePath[];
extern u32 TextureHeap_Alloc(u32 sizeBytes);
extern u32 PaletteHeap_Alloc(u32 sizeBytes);

const ShadowAlphaAllocationResource gGraphicsShadowAlphaAllocationResources[2] = {
    { gGraphicsShadowAlphaTexturePath, TextureHeap_Alloc, 0 },
    { gGraphicsShadowAlphaPalettePath, PaletteHeap_Alloc, 1 },
};
