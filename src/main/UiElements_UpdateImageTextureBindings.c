#include "ui_element.h"

extern void *UiResource_ResolveTexture(u32 resource, u32 textureId);

void UiElements_UpdateImageTextureBindings(UiElementStorage *storage, s32 enabled)
{
    UiImageElement *image;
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
        image = (UiImageElement *)storage->elements[i];
        if (image->header.kind == UI_ELEMENT_KIND_IMAGE) {
            if (enabled == 0) {
                image->texture = (void *)z;
            } else {
                image->texture = UiResource_ResolveTexture(storage->resource, ((UiImageElementDescriptor *)image->header.descriptor)->textureId);
            }
        }
        i--;
    }
cond:
    if (i >= 0) goto body;
}
