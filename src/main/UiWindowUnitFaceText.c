#include "ui_object.h"

typedef struct {
    u16 layoutId;
    u16 faceDrawElementId;
    u16 initialHiddenElementId;
    u16 initialFlaggedElementId;
    u16 statePaletteImageElementIds[2];
    u16 statGaugeElementId;
    u16 growthStageFirstDigitElementId;
    u16 growthStageTrailingDigitElementIds[1];
    u16 currentPrimaryResourceDigitElementIds[3];
    u16 h18;
    u16 maximumPrimaryResourceDigitElementIds[3];
    u16 currentSecondaryResourceDigitElementIds[3];
    u16 h26;
    u16 maximumSecondaryResourceDigitElementIds[3];
    u16 unitStateIconElementId;
    u16 messageTextElementId;
} UiUnitFaceTextVariantElementIds;

const UiUnitFaceTextVariantElementIds gUiWindowUnitFaceTextVariantElementIds[] = {
    {
        0x01, 0x03, 0x1f, 0x21, {0x01, 0x02}, 0x1e, 0x07, {0x08},
        {0x0b, 0x0c, 0x0d}, 0x0e, {0x0f, 0x10, 0x11}, {0x14, 0x15, 0x16}, 0x17, {0x18, 0x19, 0x1a}, 0x20, 0x05,
    },
    {
        0x02, 0x03, 0x22, 0x24, {0x01, 0x02}, 0x1e, 0x07, {0x08},
        {0x0b, 0x0c, 0x0d}, 0x0e, {0x0f, 0x10, 0x11}, {0x14, 0x15, 0x16}, 0x17, {0x18, 0x19, 0x1a}, 0x23, 0x05,
    },
};


typedef struct UiUnitFaceTextTextureRectView {
    u8 pad0[2];
    s16 y;
    u8 pad4[2];
    u16 height;
} UiUnitFaceTextTextureRectView;

typedef struct UiUnitFaceTextWindowView {
    UiObj base;
    u8 unk_7c[0x4];
    s32 unitHandle;
    u8 windowState;
    u8 layoutVariantIndex;
    u16 messageId;
    u8 textAlignmentMode;
    u8 pad89[3];
    s32 paletteCycleFrame;
    s16 initialStatusImageY;
    u16 initialStatusImageHeight;
    s16 initialStatusTextureY;
    u16 initialStatusTextureHeight;
    s32 unitFlagsBit0Set : 1;
    s32 unitFlagsBit2Set : 1;
    s32 unitFlagsBits0And1Set : 1;
    s32 extraImagesEnabled : 1;
    s32 textHalfIntensity : 1;
    s32 statusPaletteCycleSuppressed : 1;
    s32 faceTextRefreshPending : 1;
    s32 faceAndTextCleared : 1;
    s32 pad98b : 24;
    s32 pendingFaceUnitHandle;
    s32 faceTextureHandle;
} UiUnitFaceTextWindowView;

extern void *gUiWindowSharedStatusLayoutResource;
extern const u8 gUiWindowUnitFaceTextVariantZeroTransitionPreset[];
extern const u8 gUiWindowUnitFaceTextPaletteCycle[];
extern s32 gUiWindowSharedTextChoiceAndSequenceStorage;

extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, void *layoutResource, s32 layoutId, UiUnitFaceTextWindowView *parentObject);
extern void *UiElement_FindById(void *elementStorage, s32 elementId);
extern void UiImage_SetRelativePolygonId(void *image, s32 polygonIdOffset);
extern void *UiTexture_GetRect(void *texture, s32 rectangleIndex);
extern void UiElement_SetDrawCallback(void *element, void *drawCallback, UiUnitFaceTextWindowView *callbackData, s32 callbackFlags);
extern void UiElement_SetVisibleWithChildren(void *element, s32 visible);
extern void UiText_Clear(void *textElement);
extern void UiObj_SetRect(UiUnitFaceTextWindowView *object, s32 x, s32 y, s32 width, s32 height);
extern void UiObj_ConfigureTransitions(UiUnitFaceTextWindowView *object, const void *descriptors);
extern void UiWindow_ReleaseUnitFaceTexture(s32 faceTextureHandle);
extern s32 UiWindow_AcquireUnitFaceTexture(s32 unitAddress, s32 *retryAllowedOut);
extern s32 UiWindow_IsUnitFaceTexturePending(s32 faceTextureHandle);
extern void UiText_SetMessage(void *textElement, u32 messageId, s32 z);
extern s32 Msg_MeasureMaxLineWidth(s32 messageId, s32 arg);
extern void UiText_SetAlignment(void *textElement, u8 alignment);
extern s32 Unit_PassesEquippedItemAbilityGroupAvailabilityGate(s32 unit);
extern void UiImage_SetPaletteIndex(void *imageElement, s32 paletteIndex);
extern s32 Stub_ReturnZero(UiUnitFaceTextWindowView *o, s32 a);
extern void UiWindow_DrawUnitFaceTexture();

extern void UiWindow_ClearUnitFaceTexture(void *window);
extern u32 Unit_GetProperty(s32 unit, s32 propertyId);
extern void UiImage_SetTextureRectIndex(UiImageElement *imageElement, s32 textureRectIndex);
extern void UiText_SetPaletteIndex(UiTextElement *textElement, u8 paletteIndex);
extern void UiNumber_UpdateDigitImages(UiImageElement *digitImages, s32 digitTextureRectBase, s32 digitCount, s32 formatFlags, s32 value);
extern u32 BattleSlot_GetProperty(u32 battleSlot, s32 propertyId);

#pragma opt_propagation off
void UiWindow_ClearFaceAndText(UiUnitFaceTextWindowView *window)
{
    const UiUnitFaceTextVariantElementIds *variant;
    if (window == 0) {
        return;
    }
    variant = &gUiWindowUnitFaceTextVariantElementIds[window->layoutVariantIndex];
    UiText_Clear(UiElement_FindById(&window->base.elementStorage, variant->messageTextElementId));
    UiWindow_ClearUnitFaceTexture(window);
    window->unitHandle = 0;
}
#pragma opt_propagation reset

static inline BOOL fl(s32 unit, u32 unitFlagMask)
{
    return (Unit_GetProperty(unit, 8) & unitFlagMask) != 0;
}

#pragma opt_lifetimes off
static inline void set458(UiTextElement *textElement, UiUnitFaceTextWindowView *windowState)
{
    UiText_SetPaletteIndex(textElement, windowState->unitFlagsBit0Set != 0 ? 0xd : 0);
}

void UiWindow_UpdateUnitFaceTextStats(UiUnitFaceTextWindowView *window)
{
    UiImageElement *element;
    u32 r5;
    s32 i;
    s32 n;
    const UiUnitFaceTextVariantElementIds *variantElementIds;
    s32 imagePaletteIndex;
    u16 *gaugeTextureRect;

    if (window->unitHandle == 0) {
        return;
    }
    window->unitFlagsBit0Set = 0;
    if (fl(window->unitHandle, 1)) {
        window->unitFlagsBit0Set = 1;
    }
    window->unitFlagsBit2Set = 0;
    if (fl(window->unitHandle, 4)) {
        window->unitFlagsBit2Set = 1;
    }
    window->unitFlagsBits0And1Set = 0;
    if (window->unitFlagsBit0Set != 0) {
        if (fl(window->unitHandle, 2)) {
            window->unitFlagsBits0And1Set = 1;
        }
    }
    variantElementIds = &gUiWindowUnitFaceTextVariantElementIds[window->layoutVariantIndex];
    if (window->unitFlagsBit0Set != 0) {
        imagePaletteIndex = 3;
    } else {
        imagePaletteIndex = 0;
    }
    i = 0;
    goto c1;
b1:
    UiImage_SetPaletteIndex(UiElement_FindById(&window->base.elementStorage, variantElementIds->statePaletteImageElementIds[i]), imagePaletteIndex);
    i++;
c1:
    if (i < 2) goto b1;
    set458(UiElement_FindById(&window->base.elementStorage, variantElementIds->messageTextElementId), window);
    if (window->unitFlagsBit0Set != 0) {
        imagePaletteIndex = 1;
    } else {
        imagePaletteIndex = 0;
    }
    i = 0;
    goto c2;
b2:
    UiImage_SetPaletteIndex(UiElement_FindById(&window->base.elementStorage, ((u16 *)variantElementIds)[7 + i]), imagePaletteIndex);
    i++;
c2:
    if (i < 2) goto b2;
    element = UiElement_FindById(&window->base.elementStorage, variantElementIds->growthStageFirstDigitElementId);
    UiNumber_UpdateDigitImages(element, 0, 2, 0, Unit_GetProperty(window->unitHandle, 0xe));
    n = Unit_GetProperty(window->unitHandle, 0x1d);
    i = 0;
    goto c3;
b3:
    r5 = (u32)UiElement_FindById(&window->base.elementStorage, variantElementIds->currentPrimaryResourceDigitElementIds[i]);
    UiImage_SetPaletteIndex((UiImageElement *)r5, imagePaletteIndex);
    if (n > 0x3e7) {
        UiImage_SetTextureRectIndex((UiImageElement *)r5, 10);
        ((UiImageElement *)r5)->header.visible = 1;
    }
    i++;
c3:
    if (i < 3) goto b3;
    if (n <= 0x3e7) {
        element = UiElement_FindById(&window->base.elementStorage, variantElementIds->currentPrimaryResourceDigitElementIds[0]);
        UiNumber_UpdateDigitImages(element, 0, 3, 0, n);
    }
    UiImage_SetPaletteIndex(UiElement_FindById(&window->base.elementStorage, variantElementIds->h18), imagePaletteIndex);
    n = Unit_GetProperty(window->unitHandle, 0x1e);
    i = 0;
    goto c4;
b4:
    r5 = (u32)UiElement_FindById(&window->base.elementStorage, variantElementIds->maximumPrimaryResourceDigitElementIds[i]);
    UiImage_SetPaletteIndex((UiImageElement *)r5, imagePaletteIndex);
    if (n > 0x3e7) {
        UiImage_SetTextureRectIndex((UiImageElement *)r5, 0x16);
        ((UiImageElement *)r5)->header.visible = 1;
    }
    i++;
c4:
    if (i < 3) goto b4;
    if (n <= 0x3e7) {
        element = UiElement_FindById(&window->base.elementStorage, variantElementIds->maximumPrimaryResourceDigitElementIds[0]);
        UiNumber_UpdateDigitImages(element, 0xc, 3, 0, n);
    }
    i = 0;
    goto c5;
b5:
    UiImage_SetPaletteIndex(UiElement_FindById(&window->base.elementStorage, variantElementIds->currentSecondaryResourceDigitElementIds[i]), imagePaletteIndex);
    i++;
c5:
    if (i < 3) goto b5;
    element = UiElement_FindById(&window->base.elementStorage, variantElementIds->currentSecondaryResourceDigitElementIds[0]);
    UiNumber_UpdateDigitImages(element, 0, 3, 0, Unit_GetProperty(window->unitHandle, 0x1f));
    UiImage_SetPaletteIndex(UiElement_FindById(&window->base.elementStorage, variantElementIds->h26), imagePaletteIndex);
    i = 0;
    goto c6;
b6:
    UiImage_SetPaletteIndex(UiElement_FindById(&window->base.elementStorage, variantElementIds->maximumSecondaryResourceDigitElementIds[i]), imagePaletteIndex);
    i++;
c6:
    if (i < 3) goto b6;
    element = UiElement_FindById(&window->base.elementStorage, variantElementIds->maximumSecondaryResourceDigitElementIds[0]);
    UiNumber_UpdateDigitImages(element, 0xc, 3, 0, Unit_GetProperty(window->unitHandle, 0x20));
    if (window->layoutVariantIndex == 1) {
        u32 optionalImagesEnabled;
        if (window->extraImagesEnabled != 0) {
            optionalImagesEnabled = 1;
        } else {
            optionalImagesEnabled = 0;
        }
        element = UiElement_FindById(&window->base.elementStorage, 0x20);
        element->header.visible = optionalImagesEnabled;
        element = UiElement_FindById(&window->base.elementStorage, 0x21);
        element->header.visible = optionalImagesEnabled;
    }
    element = UiElement_FindById(&window->base.elementStorage, variantElementIds->unitStateIconElementId);
    r5 = 1;
    if (window->unitFlagsBit2Set != 0) {
        UiImage_SetTextureRectIndex(element, 0x1d);
    } else if (window->unitFlagsBits0And1Set != 0) {
        UiImage_SetTextureRectIndex(element, 0x1c);
    } else {
        r5 = 0;
    }
    element->header.visible = r5;
    n = Unit_GetProperty(window->unitHandle, 1);
    if (n == 0) {
        r5 = 0;
    } else {
        r5 = BattleSlot_GetProperty(n, 0x35);
    }
    element = UiElement_FindById(&window->base.elementStorage, variantElementIds->statGaugeElementId);
    gaugeTextureRect = UiTexture_GetRect(element->texture, element->rectIndex);
    {
        u32 fullGaugeHeight = window->initialStatusTextureHeight;
        u16 visibleGaugeHeight;
        u32 croppedGaugeHeight;
        i = (fullGaugeHeight * r5) / 100;
        if (i == 0) {
            if (r5 != 0) {
                i = 1;
            }
        }
        croppedGaugeHeight = fullGaugeHeight - i;
        visibleGaugeHeight = i;
        element->header.yBits = (u16)window->initialStatusImageY + croppedGaugeHeight;
        element->header.heightBits = visibleGaugeHeight;
        gaugeTextureRect[1] = (u16)window->initialStatusTextureY + croppedGaugeHeight;
        gaugeTextureRect[3] = visibleGaugeHeight;
    }
}
#pragma opt_lifetimes reset

s32 UiWindow_HandleUnitFaceTextMessage(UiUnitFaceTextWindowView *window, s32 *message)
{
    const UiUnitFaceTextVariantElementIds *variantElements;
    UiLayoutHeader *layoutBounds;
    UiImageElement *imageElement;
    UiUnitFaceTextTextureRectView *textureRect;
    UiTextElement *textElement;
    s32 i;
    s32 faceAcquireRetryAllowed;
    s32 textAlignmentEnabled;
    s32 b2;
    s32 paletteCycleEnabled;
    s32 equippedItemGateResult;
    s32 fl;
    void *BBp;
    s16 layoutVariantIndex;
    s32 variantRecordByteOffset;
    s32 layoutId;
    s32 requestedLayoutVariantIndex;
    void *statusLayoutResource;

    switch (*message) {
    case 1:
        window->windowState = 1;
        *(u32 *)((u8 *)window + 0x98) = 0;
        window->faceAndTextCleared = 1;
        requestedLayoutVariantIndex = message[1];
        if (requestedLayoutVariantIndex >= 2) requestedLayoutVariantIndex = 0;
        window->layoutVariantIndex = requestedLayoutVariantIndex;
        window->unitHandle = 0;
        window->pendingFaceUnitHandle = 0;
        window->faceTextureHandle = 0;
        statusLayoutResource = gUiWindowSharedStatusLayoutResource;
        variantElements = &gUiWindowUnitFaceTextVariantElementIds[0];
        layoutVariantIndex = ((volatile UiUnitFaceTextWindowView *)window)->layoutVariantIndex;
        variantRecordByteOffset = layoutVariantIndex * 0x32;
        layoutId = *(u16 *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + variantRecordByteOffset);
        variantElements = (const UiUnitFaceTextVariantElementIds *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + variantRecordByteOffset);
        layoutBounds = 0;
        if (window != 0) layoutBounds = UiElements_BuildFromLayout(&window->base.elementStorage, statusLayoutResource, layoutId, window);
        i = 0;
        goto lc;
    lb:
        UiImage_SetRelativePolygonId(UiElement_FindById(&window->base.elementStorage, variantElements->statePaletteImageElementIds[i]), 0);
        i++;
    lc:
        if (i < 2) goto lb;
        imageElement = UiElement_FindById(&window->base.elementStorage, variantElements->statGaugeElementId);
        window->initialStatusImageY = imageElement->header.y;
        window->initialStatusImageHeight = imageElement->header.heightBits;
        textureRect = UiTexture_GetRect(imageElement->texture, imageElement->rectIndex);
        window->initialStatusTextureY = textureRect->y;
        window->initialStatusTextureHeight = textureRect->height;
        imageElement = UiElement_FindById(&window->base.elementStorage, variantElements->faceDrawElementId);
        UiElement_SetDrawCallback(imageElement, UiWindow_DrawUnitFaceTexture, window, (window->layoutVariantIndex == 0 ? 2 : 3) & 0xff);
        UiElement_SetVisibleWithChildren(UiElement_FindById(&window->base.elementStorage, variantElements->initialHiddenElementId), 0);
        imageElement = UiElement_FindById(&window->base.elementStorage, variantElements->initialFlaggedElementId);
        imageElement->header.flagsWord |= UI_ELEMENT_FLAG_BOUNDS_COLLECTION;
        UiText_Clear(UiElement_FindById(&window->base.elementStorage, variantElements->messageTextElementId));
        UiObj_SetRect(window, layoutBounds->originX, layoutBounds->originY, layoutBounds->width, layoutBounds->height);
        UiObj_ConfigureTransitions(window, gUiWindowUnitFaceTextVariantZeroTransitionPreset + window->layoutVariantIndex * 16);
        window->windowState = 2;
        break;
    case 3:
        UiWindow_UpdateUnitFaceTextStats(window);
        window->paletteCycleFrame = 0;
        window->windowState = 3;
        break;
    case 5:
        window->windowState = 4;
        break;
    case 8:
        variantElements = (const UiUnitFaceTextVariantElementIds *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + window->layoutVariantIndex * 0x32);
        if (window->pendingFaceUnitHandle != 0) {
            if (window->faceTextureHandle != 0) {
                UiWindow_ReleaseUnitFaceTexture(window->faceTextureHandle);
                window->faceTextureHandle = 0;
            }
            window->faceTextureHandle = UiWindow_AcquireUnitFaceTexture(window->pendingFaceUnitHandle, &faceAcquireRetryAllowed);
            if (window->faceTextureHandle != 0 || faceAcquireRetryAllowed == 0) window->pendingFaceUnitHandle = 0;
        } else {
            if (window->faceTextRefreshPending != 0) {
                if (window->faceTextureHandle != 0) {
                    window->faceTextRefreshPending = UiWindow_IsUnitFaceTexturePending(window->faceTextureHandle);
                    if (window->faceTextRefreshPending == 0) {
                        textAlignmentEnabled = 0;
                        textElement = UiElement_FindById(&window->base.elementStorage, variantElements->messageTextElementId);
                        if (gUiWindowSharedTextChoiceAndSequenceStorage != -1) {
                            textElement->textFlags = 1;
                            textElement->bufferAddress = gUiWindowSharedTextChoiceAndSequenceStorage;
                            UiText_SetMessage(textElement, window->messageId, 0);
                        } else {
                            textElement->textFlags = 0;
                            UiText_SetMessage(textElement, window->messageId, 0);
                        }
                        textElement->header.dimmed = (window->textHalfIntensity != 0);
                        switch (window->textAlignmentMode) {
                        case 0:
                            break;
                        case 1:
                            textAlignmentEnabled = 1;
                            break;
                        case 2:
                            if (Msg_MeasureMaxLineWidth(window->messageId, 0) > textElement->header.widthBits) textAlignmentEnabled = 1;
                            break;
                        }
                        UiText_SetAlignment(textElement, textAlignmentEnabled != 0);
                    }
                } else {
                    window->faceTextRefreshPending = 0;
                }
            }
            if (window->unitHandle != 0) {
                paletteCycleEnabled = 0;
                if (window->statusPaletteCycleSuppressed == 0) {
                    equippedItemGateResult = Unit_PassesEquippedItemAbilityGroupAvailabilityGate(window->unitHandle);
                    if (equippedItemGateResult != 0) paletteCycleEnabled = 1;
                }
                if (paletteCycleEnabled != 0) {
                    window->paletteCycleFrame = window->paletteCycleFrame + 1;
                    if (window->paletteCycleFrame == 0x40) window->paletteCycleFrame = 0;
                }
            }
        }
        break;
    case 10:
        if (window->unitHandle != 0) {
            imageElement = (UiImageElement *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + window->layoutVariantIndex * 0x32);
            imageElement = UiElement_FindById(&window->base.elementStorage, ((const UiUnitFaceTextVariantElementIds *)imageElement)->statGaugeElementId);
            UiTexture_GetRect(imageElement->texture, imageElement->rectIndex);
            paletteCycleEnabled = 0;
            if (window->statusPaletteCycleSuppressed == 0) {
                equippedItemGateResult = Unit_PassesEquippedItemAbilityGroupAvailabilityGate(window->unitHandle);
                if (equippedItemGateResult != 0) paletteCycleEnabled = 1;
            }
            if (paletteCycleEnabled != 0) {
                UiImage_SetPaletteIndex(imageElement, gUiWindowUnitFaceTextPaletteCycle[(u32)window->paletteCycleFrame >> 3]);
            } else {
                UiImage_SetPaletteIndex(imageElement, 1);
            }
        }
        break;
    case 4:
        window->windowState = 5;
        break;
    case 6:
        UiWindow_ClearFaceAndText(window);
        window->faceAndTextCleared = 1;
        window->windowState = 6;
        break;
    case 2:
        window->faceTextRefreshPending = 0;
        UiWindow_ClearFaceAndText(window);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}
