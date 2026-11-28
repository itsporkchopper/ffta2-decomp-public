#include "types.h"

typedef struct {
    u8 elementCount;
    u8 b1;
    u8 pad2[2];
    s16 originX;
    s16 originY;
} UiLayoutOriginHeaderPrefixView;

typedef struct {
    u8 pad0[5];
    u8 kind;
    u8 b6;
    u8 pad7;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
} UiElementDescriptorPrefixView;

typedef struct {
    UiElementDescriptorPrefixView *descriptor;
    void *elementStorage;
    u32 opacityWeight : 8;
    u32 intensityWeight : 8;
    u32 f8_2 : 3;
    u32 kind : 3;
    u32 enabled : 1;
    u32 f23 : 1;
    u32 f24 : 2;
    u32 f26 : 1;
    u32 dimmed : 1;
    u32 imageColorZeroOpaque : 1;
    u32 imageTextureWidthOverride : 1;
    u32 f30 : 2;
    s16 x;
    s16 y;
    s16 width;
    s16 height;
    u8 pad14[0xa];
    u16 associatedRecordSpan;
} UiElementCommonAndCallbackAccessView;

typedef struct {
    UiLayoutOriginHeaderPrefixView *layout;
    UiElementCommonAndCallbackAccessView **elements;
    s32 elementCount;
    u32 resource;
    u8 pad10[4];
    u32 f14;
    u8 pad18[4];
    u32 drawElements : 1;
    u32 f1c_1 : 1;
    u32 f1c_2 : 1;
} UiLayoutElementStorageSubview;

extern UiLayoutOriginHeaderPrefixView *UiResource_FindLayoutById(u32 resource, u32 layoutId);
extern UiElementDescriptorPrefixView *UiLayout_GetElementData();
extern s32 UiElement_GetRuntimeSize(u32 elementKind);
extern s32 UiElement_GetDescriptorSize(u32 elementKind);
extern UiElementCommonAndCallbackAccessView **Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 c, s32 fromFront);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void UiElement_InitCallbackData(UiElementCommonAndCallbackAccessView *callbackElement, u32 a);
extern void UiText_InitElementData(UiElementCommonAndCallbackAccessView *textElement, u32 a);
extern void UiImage_InitFromDescriptor(UiElementCommonAndCallbackAccessView *imageElement, u32 resource, s32 k);
extern void UiElement_InitChildList(UiElementCommonAndCallbackAccessView *childListElement, u32 resource, u32 parentObject);
extern u16 UiElement_GetAssociatedRecordSpan(UiElementCommonAndCallbackAccessView *callbackElement);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

UiLayoutOriginHeaderPrefixView *UiElements_BuildFromLayout(UiLayoutElementStorageSubview *storageArg, u32 resourceArg, u32 layoutId, u32 parentObject)
{
    UiElementCommonAndCallbackAccessView *currentElement;
    UiElementDescriptorPrefixView *descriptor;
    u32 resource = resourceArg;
    s32 imageIndex;
    UiLayoutOriginHeaderPrefixView *layout;
    UiLayoutElementStorageSubview *storage = storageArg;
    UiElementCommonAndCallbackAccessView *element;
    s32 elementIndex;
    s32 storageSize;
    s32 signedStorageSize;
    s32 elementCount;

    layout = UiResource_FindLayoutById(resource, layoutId);
    imageIndex = 0;
    if (layout == 0) {
        return 0;
    }
    elementCount = layout->elementCount;
    storageSize = elementCount * 4;
    descriptor = UiLayout_GetElementData(layout);
    elementIndex = 0;
    goto c1;
b1:
    storageSize += UiElement_GetRuntimeSize(descriptor->kind);
    descriptor = (UiElementDescriptorPrefixView *)((u8 *)descriptor + UiElement_GetDescriptorSize(descriptor->kind));
    elementIndex++;
c1:
    if (elementIndex < elementCount) goto b1;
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
    element = (UiElementCommonAndCallbackAccessView *)((u8 *)storage->elements + elementCount * 4);
    elementIndex = 0;
    goto c2;
b2:
    {
        storage->elements[elementIndex] = element;
        element->descriptor = descriptor;
        *(u32 *)((u8 *)element + 8) = 0;
        element->kind = descriptor->kind;
        element->enabled = descriptor->b6;
        element->x = descriptor->x - layout->originX;
        element->y = descriptor->y - layout->originY;
        element->width = descriptor->width;
        element->height = descriptor->height;
        element->elementStorage = storage;
        element->opacityWeight = 0x1f;
        element->intensityWeight = 0x1f;
        element->dimmed = 0;
        element->imageColorZeroOpaque = 0;
        element->f23 = descriptor->b6 >> 1;
        element->f24 = descriptor->b6 >> 2;
        element->f26 = descriptor->b6 >> 4;
        ((volatile UiElementCommonAndCallbackAccessView *)element)->imageTextureWidthOverride = 0;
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
        element = (UiElementCommonAndCallbackAccessView *)((u8 *)element + UiElement_GetRuntimeSize(descriptor->kind));
        descriptor = (UiElementDescriptorPrefixView *)((u8 *)descriptor + UiElement_GetDescriptorSize(descriptor->kind));
        elementIndex++;
    }
c2:
    if (elementIndex < elementCount) goto b2;
    elementIndex = 0;
    goto c3;
b3:
    currentElement = storage->elements[elementIndex];
    if (currentElement->kind == 1) {
        currentElement->associatedRecordSpan = UiElement_GetAssociatedRecordSpan(currentElement);
    }
    elementIndex++;
c3:
    if (elementIndex < elementCount) goto b3;
    return layout;
}
