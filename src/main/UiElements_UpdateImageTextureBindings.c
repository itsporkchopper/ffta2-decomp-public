#include "types.h"

typedef struct {
    u8 pad0[0x14];
    u8 textureId;
} UiImageTextureDescriptor;

typedef struct {
    UiImageTextureDescriptor *descriptor;
    u8 pad4[4];
    u32 lo : 19;
    u32 kind : 3;
    u32 hi : 10;
    u8 padc[8];
    void *texture;
} UiImageTextureAccess;

typedef struct {
    u32 f0;
    UiImageTextureAccess **elements;
    s32 elementCount;
    void *resource;
} UiElementResourceAccess;

extern void *UiResource_ResolveTexture(void *a, u32 b);

void UiElements_UpdateImageTextureBindings(UiElementResourceAccess *storage, s32 enabled)
{
    UiImageTextureAccess *image;
    s32 i;
    u32 z;

    if (storage == 0 || storage->resource == 0 || storage->elements == 0) {
        return;
    }
    z = 0;
    i = storage->elementCount - 1;
    goto cond;
body:
    {
        image = storage->elements[i];
        if (image->kind == 2) {
            if (enabled == 0) {
                image->texture = (void *)z;
            } else {
                image->texture = UiResource_ResolveTexture(storage->resource, image->descriptor->textureId);
            }
        }
        i--;
    }
cond:
    if (i >= 0) goto body;
}
