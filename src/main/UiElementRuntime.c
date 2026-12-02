#include "ui_list.h"

typedef struct { u8 format[4]; } UiSpacePaddedNumberFormat;
typedef struct { u8 format[5]; } UiZeroPaddedNumberFormat;
typedef struct { s8 limits[3]; } UiImagePhaseLimits;

/* 12 bytes: the space-padded format, the zero-padded format at +4 and the
   image phase limits at +9. Declared as its first 4-byte format: the digit
   update's copy scheduling depends on that declared size. */
extern UiSpacePaddedNumberFormat gUiDigitFormatsAndImagePhaseLimits;

UiLayoutHeader *UiElements_BuildFromLayout(UiElementStorage *storageArg, u32 resourceArg, u32 layoutId, u32 parentObject);

extern UiLayoutHeader *UiResource_FindLayoutById(u32 resource, u32 layoutId);

#pragma opt_strength_reduction off

extern void OS_SPrintf(char *out, char *fmt, s32 v);
extern void UiImage_SetTextureRectIndex(UiImageElement *imageElement, u8 textureRectIndex);

void UiNumber_UpdateDigitImages(UiImageElement *images, s32 base, s32 fieldWidth, u32 flags, s32 value)
{
    UiSpacePaddedNumberFormat spaceFormat;
    UiZeroPaddedNumberFormat zeroFormat;
    char digitText[19];
    s32 powerOfTen;
    s32 i;

    spaceFormat = gUiDigitFormatsAndImagePhaseLimits;
    zeroFormat = *(UiZeroPaddedNumberFormat *)((u8 *)&gUiDigitFormatsAndImagePhaseLimits + 4);
    powerOfTen = 1;
    if (fieldWidth == 0) {
        return;
    }
    i = 0;
    goto c1;
l1:
    powerOfTen = powerOfTen * 10;
    i++;
c1:
    if (i < fieldWidth) goto l1;
    if (value < 0) {
        return;
    }
    if (value > powerOfTen - 1) {
        value = powerOfTen - 1;
    }
    if (value >= 0x5f5e0ff) {
        value = 0x5f5e0ff;
    }
    if (flags & 1) {
        zeroFormat.format[2] = fieldWidth + 0x30;
        OS_SPrintf(digitText, (char *)&zeroFormat, value);
    } else {
        spaceFormat.format[1] = fieldWidth + 0x30;
        OS_SPrintf(digitText, (char *)&spaceFormat, value);
    }
    i = 0;
    goto c2;
l2:
    {
        s32 character = digitText[i];
        if (character == 0x20) {
            images->header.visible = 0;
        } else {
            UiImage_SetTextureRectIndex(images, base + character - 0x30);
            images->header.visible = 1;
        }
        images++;
        i++;
    }
c2:
    if (i < fieldWidth) goto l2;
}
#pragma opt_strength_reduction reset

void UiImage_SetWidthPercent(UiImageElement *image, u32 percentage)
{
    u32 widthProduct = image->header.descriptor->widthBits;
    u16 storedWidth;
    widthProduct = widthProduct * percentage;
    storedWidth = widthProduct / 100;
    image->header.widthBits = storedWidth;
    image->header.visible = (storedWidth != 0);
    image->header.imageWidthOverride = 1;
}

extern u8 gUiImageNextPolygonIdStorage;

u8 UiImage_NextPolygonId(void)
{
    u8 polygonId;
    if (gUiImageNextPolygonIdStorage < 5) gUiImageNextPolygonIdStorage = 5;
    polygonId = gUiImageNextPolygonIdStorage;
    gUiImageNextPolygonIdStorage++;
    if (gUiImageNextPolygonIdStorage > 0x14) gUiImageNextPolygonIdStorage = 5;
    return polygonId;
}

typedef struct {
    u8 pad0[0x38];
    s32 textureAddress;
} UiTextureUploadAccess;

extern void GraphicsTransfer_QueueBuffer(s32 source, s32 destination, s32 byteCount, s32 freeSource);

void UiImage_QueueTextureUpload(UiImageElement *image, s32 uploadIndex, s32 sourceAddress, s32 byteCount)
{
    UiTextureUploadAccess *texture = image->texture;
    if (sourceAddress == 0) {
        return;
    }
    if (image->header.storage->perCellTextBuffers != 0) {
        uploadIndex = image->header.storage->currentCellIndex;
    }
    GraphicsTransfer_QueueBuffer(sourceAddress, byteCount * uploadIndex + texture->textureAddress, byteCount, 0);
}

extern u8 Graphics_AdvancePolygonId(void);

void UiImage_UpdatePolygonId(UiImageElement *image)
{
    if (image->drawMode & UI_IMAGE_DRAW_MODE_UI_POLYGON_IDS) {
        image->polygonId = UiImage_NextPolygonId();
        return;
    }
    image->polygonId = Graphics_AdvancePolygonId();
}

void UiImage_ClearPolygonId(UiImageElement *image)
{
    image->polygonId = 0;
}

extern UiList *UiList_Create(UiListCreateInfo *createInfo);
extern void UiObj_SetRect(UiList *object, s32 x, s32 y, u32 width, u32 height);
extern void UiElements_SetTextBufferSlotBlockCount(void *elementStorage, s32 slotBlockCount);
extern void UiObj_AttachChild(void *parentNode, UiList *childNode);

s32 UiElement_InitChildList(UiChildListElement *element, u32 resource, u8 *parentObject)
{
    UiChildListElementDescriptor *descriptor = (UiChildListElementDescriptor *)element->header.descriptor;
    UiLayoutHeader *layout = UiResource_FindLayoutById(resource, descriptor->layoutId);
    UiElementStorage *owner = element->header.storage;
    UiList *childList;
    UiObj *renderObject;
    UiListCreateInfo createInfo;

    createInfo.drawCallbackContext = parentObject;
    createInfo.cellWidth = layout->width;
    createInfo.cellHeight = layout->height;
    createInfo.drawCallback = 0;
    createInfo.owner = parentObject;
    createInfo.columnCount = descriptor->columnCount;
    createInfo.rowCount = descriptor->rowCount;
    createInfo.unk_14 = 0;
    createInfo.cellLayout = layout;
    childList = element->childList = UiList_Create(&createInfo);
    UiObj_SetRect(childList, (s16)(layout->originX - owner->layout->originX), (s16)(layout->originY - owner->layout->originY),
                  (u16)(layout->width * descriptor->columnCount), (u16)(layout->height * descriptor->rowCount));
    childList->unk_90 = childList->object.widthBits;
    childList->viewportHeightLimit = childList->object.heightBits;
    childList->minimumRowCount = descriptor->rowCount;
    childList->unk_9a = descriptor->columnCount;
    childList->scrollbarEnabled = ((descriptor->header.flags >> 5) & 1) != 0;
    childList->scrollbarTrackColorIndex = descriptor->scrollbarTrackColorIndex;
    childList->scrollbarThumbColorIndex = descriptor->scrollbarThumbColorIndex;
    childList->hasScrollableRows = 0;
    childList->scrollbarSideMode = 0;
    childList->scrollbarXOffset = 0;
    renderObject = childList->renderObject;
    renderObject->elementStorage.flagsWord |= 2;
    renderObject->elementStorage.cellRowCount = descriptor->rowCount;
    renderObject->elementStorage.cellColumnCount = descriptor->columnCount;
    UiElements_SetTextBufferSlotBlockCount(&renderObject->elementStorage, (s8)parentObject[0x37]);
    UiElements_BuildFromLayout(&renderObject->elementStorage, resource, descriptor->layoutId, 0);
    if (&renderObject->elementStorage != 0) {
        renderObject->elementStorage.flagsWord &= ~1;
    }
    UiObj_AttachChild(parentObject, childList);
    return 0;
}

s32 UiElement_GetDescriptorSize(u32 kind)
{
    switch (kind) {
    case 1:
        return 0x14;
    case 3:
        return 0x10;
    case 2:
        return 0x18;
    case 4:
        return 0x18;
    default:
        return 0;
    }
}

s32 UiElement_GetRuntimeSize(u32 kind)
{
    switch (kind) {
    case 1:
        return 0x20;
    case 3:
        return 0x28;
    case 2:
        return 0x24;
    case 4:
        return 0x18;
    default:
        return 0;
    }
}

extern UiElementDescriptor *UiLayout_GetElementData();
extern void *Mem_AllocFromHeap(s32 heapId, s32 byteCount, s32 unusedParameter, s32 fromFront);
extern void MI_CpuFill8(void *destination, s32 fillValue, s32 byteCount);
extern void UiElement_InitCallbackData(UiElement *callbackElement, u32 a);
extern void UiText_InitElementData(UiElement *textElement, u32 a);
extern void UiImage_InitFromDescriptor(UiElement *imageElement, u32 resource, s32 k);
extern u16 UiElement_GetAssociatedRecordSpan(UiElement *callbackElement);

#pragma opt_strength_reduction off
#pragma opt_lifetimes off

UiLayoutHeader *UiElements_BuildFromLayout(UiElementStorage *storageArg, u32 resourceArg, u32 layoutId, u32 parentObject)
{
    UiElement *currentElement;
    UiElementDescriptor *descriptor;
    u32 resource = resourceArg;
    s32 imageIndex;
    UiLayoutHeader *layout;
    UiElementStorage *storage = storageArg;
    UiElement *element;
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
    descriptor = (UiElementDescriptor *)((u8 *)descriptor + UiElement_GetDescriptorSize(descriptor->kind));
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
    storage->unk_14 = layout->unk_01 << 15;
    storage->resource = resource;
    storage->imageOffsetUpdatesEnabled = 0;
    descriptor = UiLayout_GetElementData(layout);
    element = (UiElement *)((u8 *)storage->elements + elementCount * 4);
    elementIndex = 0;
    goto c2;
b2:
    {
        storage->elements[elementIndex] = element;
        element->descriptor = descriptor;
        element->flagsWord = 0;
        element->kind = descriptor->kind;
        element->visible = descriptor->flags;
        element->x = descriptor->x - layout->originX;
        element->y = descriptor->y - layout->originY;
        element->width = descriptor->width;
        element->height = descriptor->height;
        element->storage = storage;
        element->opacityWeight = 0x1f;
        element->intensityWeight = 0x1f;
        element->dimmed = 0;
        element->imageColorZeroOpaque = 0;
        element->offsetGlyphPassEnabled = descriptor->flags >> 1;
        element->textAlignment = descriptor->flags >> 2;
        element->zeroPadDigits = descriptor->flags >> 4;
        ((volatile UiElement *)element)->imageWidthOverride = 0;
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
            UiElement_InitChildList((UiChildListElement *)element, resource, (u8 *)parentObject);
            break;
        }
        element = (UiElement *)((u8 *)element + UiElement_GetRuntimeSize(descriptor->kind));
        descriptor = (UiElementDescriptor *)((u8 *)descriptor + UiElement_GetDescriptorSize(descriptor->kind));
        elementIndex++;
    }
c2:
    if (elementIndex < elementCount) goto b2;
    elementIndex = 0;
    goto c3;
b3:
    currentElement = storage->elements[elementIndex];
    if (currentElement->kind == 1) {
        ((UiCallbackElement *)currentElement)->associatedRecordSpan = UiElement_GetAssociatedRecordSpan(currentElement);
    }
    elementIndex++;
c3:
    if (elementIndex < elementCount) goto b3;
    return layout;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

extern void UiText_ReleaseElementData(UiElement *textElement);
extern void Mem_Free(void *ptr);

void UiElements_ReleaseStorage(UiElementStorage *storage)
{
    UiElement **elementCursor;
    u32 i;

    if (storage == 0 || (elementCursor = storage->elements) == 0) {
        return;
    }
    i = 0;
    goto cond;
body:
    switch (elementCursor[0]->kind) {
    case 3:
        UiText_ReleaseElementData(elementCursor[0]);
        break;
    case 0:
    case 1:
    case 2:
    case 4:
        break;
    }
    i++;
    elementCursor++;
cond:
    if (i < storage->elementCount) goto body;
    Mem_Free(storage->elements);
    storage->elements = 0;
}

typedef struct {
    u8 pad0[0x24];
    s32 translationX;
    s32 translationY;
    u8 pad2c[8];
    s32 drawDepth;
    s32 renderCounter;
    u8 opacityFactor;
    u8 intensityFactor;
    u8 opacity;
    u8 intensity;
} UiElementRenderContextAccess;

typedef struct {
    s16 x, y, right, bottom;
} UiElementBounds;

typedef struct {
    u8 pad0[8];
    u16 x0;
    u16 y0;
    u8 padc[8];
    u16 x1;
    u8 pad16[0x18];
    u16 y3;
} UiQuadPositionAccess;

typedef struct {
    UiElementBounds bounds;
    UiQuadPositionAccess vertices;
} UiElementDrawScratch;

extern void ObjBounds_Append(UiElementBounds *bounds);
extern void UiElement_InvokeDrawCallback(UiElement *element, UiElementRenderContextAccess *renderContext);
extern void UiText_DrawElement(UiElement *element, UiElementRenderContextAccess *renderContext);
extern void UiImage_DrawQuad(UiElement *element, UiElementRenderContextAccess *renderContext, UiQuadPositionAccess *vertices);

void UiElements_Draw(UiElementStorage *storage, UiElementRenderContextAccess *renderContext, s32 dx, s32 dy, s32 xyScale)
{
    UiElementDrawScratch scratch;
    UiElement *element;
    u32 elementIndex;
    s32 scaleForClipping;
    s32 translatedOriginX;
    s32 translatedOriginY;

    if (renderContext->opacityFactor <= 4) {
        return;
    }
    elementIndex = 0;
    scratch.vertices.x0 = 0;
    scratch.vertices.y0 = 0;
    scratch.vertices.x1 = 0;
    scratch.vertices.y3 = 0;
    translatedOriginX = renderContext->translationX + dx;
    translatedOriginY = renderContext->translationY + dy;
    scaleForClipping = *(volatile s32 *)&xyScale;
    goto cond;
body:
    element = storage->elements[elementIndex];
    if (element->visible == 0) goto next;
    scratch.bounds.x = translatedOriginX + element->x;
    scratch.bounds.y = translatedOriginY + element->y;
    scratch.bounds.right = scratch.bounds.x + element->widthBits;
    scratch.bounds.bottom = scratch.bounds.y + element->heightBits;
    if (scaleForClipping == 0x1000) {
        if (scratch.bounds.x < 0x100 && scratch.bounds.y < 0xc0 && scratch.bounds.right > 0 && scratch.bounds.bottom > 0) goto draw;
        renderContext->renderCounter++;
        renderContext->drawDepth -= 100;
        goto next;
    }
draw:
    renderContext->opacity = (s32)(renderContext->opacityFactor * element->opacityWeight) >> 7;
    renderContext->intensity = (s32)(renderContext->intensityFactor * element->intensityWeight) >> 7;
    if (renderContext->opacity == 0) goto next;
    if (element->dimmed) {
        renderContext->intensity = renderContext->intensity >> 1;
    }
    switch (element->kind) {
    case 0:
        break;
    case 1:
        if (element->boundsCollectionEnabled) {
            ObjBounds_Append(&scratch.bounds);
        }
        if (element->drawDepthCaptureEnabled) {
            storage->capturedDrawDepth = renderContext->drawDepth;
        }
        if (((UiCallbackElement *)element)->drawCallback != 0) {
            UiElement_InvokeDrawCallback(element, renderContext);
        }
        break;
    case 3:
        UiText_DrawElement(element, renderContext);
        break;
    case 2:
        UiImage_DrawQuad(element, renderContext, &scratch.vertices);
        break;
    case 4:
        break;
    }
    renderContext->renderCounter++;
    renderContext->drawDepth -= 100;
next:
    elementIndex++;
cond:
    if (elementIndex < storage->elementCount) goto body;
}

typedef struct {
    void *p0;
    void *p4;
    u32 lo : 19;
    u32 t : 3;
    u32 f22 : 1;
    u32 hi : 9;
    u8 padc[2];
    u16 h0c;
} ElHdr;

extern const s16 gFxSinCosTable[];
extern s32 UiElement_GetLayoutRelativeX(UiElement *element);

#pragma opt_strength_reduction off

void UiElements_UpdateImageOffsets(UiElementStorage *storage)
{
    UiImagePhaseLimits phaseLimits;
    UiImageElement *image;
    s32 i;
    s32 v;
    s32 ang;
    s32 phaseLimit;
    s32 xOffset;

    phaseLimits = *(const UiImagePhaseLimits *)((const u8 *)&gUiDigitFormatsAndImagePhaseLimits + 9);
    i = storage->elementCount - 1;
    goto cond;
body:
    image = (UiImageElement *)storage->elements[i];
    if (image->header.visible == 0) goto next;
    if (image->header.kind != 2) goto next;
    v = (u8)(image->drawMode & 7);
    if (v == 0) goto next;
    if (v & 4) goto next;
    phaseLimit = phaseLimits.limits[image->phaseIndex];
    switch (image->phaseIndex) {
    case 0:
        ang = (u16)((image->phaseStep << 14) / phaseLimit);
        break;
    case 1:
        ang = (u16)(((phaseLimit - image->phaseStep) << 14) / phaseLimit);
        break;
    case 2:
        ang = 0;
        break;
    }
    xOffset = (gFxSinCosTable[(ang >> 4) * 2] * 4) / 4096;
    if (v == 1) {
        xOffset = -xOffset;
    }
    image->header.x = xOffset + UiElement_GetLayoutRelativeX(&image->header);
    image->phaseStep = image->phaseStep + 1;
    if (image->phaseStep >= phaseLimit) {
        image->phaseStep = 0;
        image->phaseIndex = image->phaseIndex + 1;
        if (image->phaseIndex == 3) {
            image->phaseIndex = 0;
        }
    }
next:
    i--;
cond:
    if (i >= 0) goto body;
}
#pragma opt_strength_reduction reset
