#include "types.h"

typedef struct {
    u8 elementCount;
    u8 b1;
    u8 pad2[2];
    s16 originX;
    s16 originY;
} UiLayoutHeaderAccess;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 b6;
    u8 pad7;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} UiElementDescriptorAccess;

typedef struct {
    UiElementDescriptorAccess *src;
    void *owner;
    u32 opacityWeight : 8;
    u32 intensityWeight : 8;
    u32 f8_2 : 3;
    u32 kind : 3;
    u32 enabled : 1;
    u32 f23 : 1;
    u32 f24 : 2;
    u32 f26 : 1;
    u32 f27 : 1;
    u32 f28 : 1;
    u32 f29 : 1;
    u32 f30 : 2;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    u8 pad14[0xa];
    u16 h1e;
} UiElementAccess;

typedef struct {
    UiLayoutHeaderAccess *layout;
    UiElementAccess **elements;
    s32 elementCount;
    u32 resource;
    u8 pad10[4];
    u32 f14;
    u8 pad18[4];
    u32 drawElements : 1;
    u32 f1c_1 : 1;
    u32 f1c_2 : 1;
} UiElementStorageAccess;

extern UiLayoutHeaderAccess *UiResource_FindLayoutById(u32 a, u32 b);
extern UiElementDescriptorAccess *UiLayout_GetElementData();
extern s32 UiElement_GetRuntimeSize(u32 t);
extern s32 UiElement_GetDescriptorSize(u32 t);
extern UiElementAccess **Mem_AllocFromHeap(s32 a, s32 b, s32 c, s32 d);
extern void MI_CpuFill8(void *p, s32 v, s32 n);
extern void UiElement_InitCallbackData(UiElementAccess *e, u32 a);
extern void UiText_InitElementData(UiElementAccess *e, u32 a);
extern void UiImage_InitFromDescriptor(UiElementAccess *e, u32 a, s32 k);
extern void UiElement_InitChildList(UiElementAccess *e, u32 a, u32 x);
extern u16 UiElement_GetAssociatedRecordSpan(UiElementAccess *e);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

UiLayoutHeaderAccess *UiElements_BuildFromLayout(UiElementStorageAccess *storageArg, u32 resourceArg, u32 id, u32 parentObject)
{
    UiElementAccess *currentElement;
    UiElementDescriptorAccess *descriptor;
    u32 resource = resourceArg;
    s32 imageIndex;
    UiLayoutHeaderAccess *layout;
    UiElementStorageAccess *storage = storageArg;
    UiElementAccess *element;
    s32 i;
    s32 storageSize;
    s32 signedStorageSize;
    s32 elementCount;

    layout = UiResource_FindLayoutById(resource, id);
    imageIndex = 0;
    if (layout == 0) {
        return 0;
    }
    elementCount = layout->elementCount;
    storageSize = elementCount * 4;
    descriptor = UiLayout_GetElementData(layout);
    i = 0;
    goto c1;
b1:
    storageSize += UiElement_GetRuntimeSize(descriptor->kind);
    descriptor = (UiElementDescriptorAccess *)((u8 *)descriptor + UiElement_GetDescriptorSize(descriptor->kind));
    i++;
c1:
    if (i < elementCount) goto b1;
    storage->layout = layout;
    storage->elementCount = elementCount;
    {
        s32 fromFront;
        signedStorageSize = storageSize;
        fromFront = storageSize < 0 ? 0 : (signedStorageSize = storageSize, 1);
        storage->elements = Mem_AllocFromHeap(3, signedStorageSize >= 0 ? signedStorageSize : -signedStorageSize, 2, fromFront);
    }
    MI_CpuFill8(storage->elements, 0, signedStorageSize);
    storage->drawElements = 1;
    storage->f14 = layout->b1 << 15;
    storage->resource = resource;
    storage->f1c_2 = 0;
    descriptor = UiLayout_GetElementData(layout);
    element = (UiElementAccess *)((u8 *)storage->elements + elementCount * 4);
    i = 0;
    goto c2;
b2:
    {
        storage->elements[i] = element;
        element->src = descriptor;
        *(u32 *)((u8 *)element + 8) = 0;
        element->kind = descriptor->kind;
        element->enabled = descriptor->b6;
        element->x = descriptor->x - layout->originX;
        element->y = descriptor->y - layout->originY;
        element->width = descriptor->width;
        element->height = descriptor->height;
        element->owner = storage;
        element->opacityWeight = 0x1f;
        element->intensityWeight = 0x1f;
        element->f27 = 0;
        element->f28 = 0;
        element->f23 = descriptor->b6 >> 1;
        element->f24 = descriptor->b6 >> 2;
        element->f26 = descriptor->b6 >> 4;
        ((volatile UiElementAccess *)element)->f29 = 0;
        switch (descriptor->kind) {
        case 1:
            UiElement_InitCallbackData(element, resource);
            break;
        case 3:
            UiText_InitElementData(element, resource);
            break;
        case 2:
            UiImage_InitFromDescriptor(element, resource, imageIndex);
            imageIndex++;
            break;
        case 4:
            UiElement_InitChildList(element, resource, parentObject);
            break;
        }
        element = (UiElementAccess *)((u8 *)element + UiElement_GetRuntimeSize(descriptor->kind));
        descriptor = (UiElementDescriptorAccess *)((u8 *)descriptor + UiElement_GetDescriptorSize(descriptor->kind));
        i++;
    }
c2:
    if (i < elementCount) goto b2;
    i = 0;
    goto c3;
b3:
    currentElement = storage->elements[i];
    if (currentElement->kind == 1) {
        currentElement->h1e = UiElement_GetAssociatedRecordSpan(currentElement);
    }
    i++;
c3:
    if (i < elementCount) goto b3;
    return layout;
}
