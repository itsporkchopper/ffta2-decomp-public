#include "types.h"

typedef struct UiUnitFaceTextVariantElementIdsView {
    u16 layoutId;
    u16 faceDrawElementId;
    u16 h4;
    u16 h6;
    u16 h8[2];
    u16 statusImageElementId;
    u8 pad0e[0x22];
    u16 textElementId;
} UiUnitFaceTextVariantElementIdsView;

typedef struct UiUnitFaceTextLayoutBoundsView {
    u8 pad0[4];
    s16 originX;
    s16 originY;
    u16 width;
    u16 height;
} UiUnitFaceTextLayoutBoundsView;

typedef struct Part {
    u8 pad0[8];
    u32 f8_0 : 27;
    u32 f8_27 : 1;
    u32 f8_28 : 2;
    u32 f8_30 : 1;
    u8 padc[4];
    u16 f10;
    u8 pad12[6];
    void *f18;
} Part;

typedef struct UiUnitFaceTextImageView {
    u8 pad0[8];
    u32 f8;
    u8 padc[2];
    s16 y;
    u8 pad10[2];
    u16 height;
    void *texture;
    u8 pad18[2];
    u8 textureRectIndex;
} UiUnitFaceTextImageView;

typedef struct Part3 {
    u8 pad0[0x18];
    s32 f18;
    u8 pad1c[0xb];
    u8 f27;
} Part3;

typedef struct UiUnitFaceTextTextureRectView {
    u8 pad0[2];
    s16 y;
    u8 pad4[2];
    u16 height;
} UiUnitFaceTextTextureRectView;

typedef struct UiUnitFaceTextWindowView {
    u8 pad0[0x24];
    u8 f24[0x5c];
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
    s32 pad98 : 4;
    s32 f98_4 : 1;
    s32 f98_5 : 1;
    s32 faceTextRefreshPending : 1;
    s32 f98_7 : 1;
    s32 pad98b : 24;
    s32 pendingFaceUnitHandle;
    s32 faceTextureHandle;
} UiUnitFaceTextWindowView;

extern void *gUiWindowSharedStatusLayoutResource;
extern UiUnitFaceTextVariantElementIdsView gUiWindowUnitFaceTextVariantElementIds[];
extern const u8 gUiWindowUnitFaceTextVariantZeroTransitionPreset[];
extern const u8 gUiWindowUnitFaceTextPaletteCycle[];
extern s32 gUiWindowSharedTextChoiceAndSequenceStorage;

extern UiUnitFaceTextLayoutBoundsView *UiElements_BuildFromLayout(void *p, void *g, s32 n, UiUnitFaceTextWindowView *o);
extern void *UiElement_FindById(void *p, s32 n);
extern void UiImage_SetRelativePolygonId(void *p, s32 v);
extern UiUnitFaceTextTextureRectView *UiTexture_GetRect(void *a, s32 b);
extern void UiElement_SetDrawCallback(void *p, void *f, UiUnitFaceTextWindowView *o, s32 c);
extern void UiElement_SetVisibleWithChildren(void *p, s32 v);
extern void UiText_Clear(void *p);
extern void UiObj_SetRect(UiUnitFaceTextWindowView *o, s32 a, s32 b, s32 c, s32 d);
extern void UiObj_ConfigureTransitions(UiUnitFaceTextWindowView *o, const void *t);
extern void UiWindow_UpdateUnitFaceTextStats(UiUnitFaceTextWindowView *o);
extern void UiWindow_ClearFaceAndText(UiUnitFaceTextWindowView *o);
extern void UiWindow_ReleaseUnitFaceTexture(s32 h);
extern s32 UiWindow_AcquireUnitFaceTexture(s32 a, s32 *out);
extern s32 UiWindow_IsUnitFaceTexturePending(s32 h);
extern void UiText_SetMessage(void *p, u32 a, s32 z);
extern s32 Msg_MeasureMaxLineWidth(s32 a, s32 b);
extern void UiText_SetAlignment(void *p, u8 f);
extern s32 Unit_PassesEquippedItemAbilityGroupAvailabilityGate(s32 h);
extern void UiImage_SetPaletteIndex(void *p, s32 v);
extern s32 Stub_ReturnZero(UiUnitFaceTextWindowView *o, s32 a);
extern void UiWindow_DrawUnitFaceTexture();

s32 UiWindow_HandleUnitFaceTextMessage(UiUnitFaceTextWindowView *window, s32 *message)
{
    UiUnitFaceTextVariantElementIdsView *variantElements;
    UiUnitFaceTextLayoutBoundsView *layoutBounds;
    UiUnitFaceTextImageView *p2;
    UiUnitFaceTextTextureRectView *textureRect;
    Part *textElement;
    s32 i;
    s32 faceAcquireRetryAllowed;
    s32 textAlignmentEnabled;
    s32 b2;
    s32 BB;
    s32 rr;
    s32 fl;
    void *BBp;
    s16 k;
    s32 off;
    s32 h0;
    s32 t;
    void *g;

    switch (*message) {
    case 1:
        window->windowState = 1;
        *(u32 *)((u8 *)window + 0x98) = 0;
        window->f98_7 = 1;
        t = message[1];
        if (t >= 2) t = 0;
        window->layoutVariantIndex = t;
        window->unitHandle = 0;
        window->pendingFaceUnitHandle = 0;
        window->faceTextureHandle = 0;
        g = gUiWindowSharedStatusLayoutResource;
        variantElements = &gUiWindowUnitFaceTextVariantElementIds[0];
        k = ((volatile UiUnitFaceTextWindowView *)window)->layoutVariantIndex;
        off = k * 0x32;
        h0 = *(u16 *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + off);
        variantElements = (UiUnitFaceTextVariantElementIdsView *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + off);
        layoutBounds = 0;
        if (window != 0) layoutBounds = UiElements_BuildFromLayout(window->f24, g, h0, window);
        i = 0;
        goto lc;
    lb:
        UiImage_SetRelativePolygonId(UiElement_FindById(window->f24, variantElements->h8[i]), 0);
        i++;
    lc:
        if (i < 2) goto lb;
        p2 = UiElement_FindById(window->f24, variantElements->statusImageElementId);
        window->initialStatusImageY = p2->y;
        window->initialStatusImageHeight = p2->height;
        textureRect = UiTexture_GetRect(p2->texture, p2->textureRectIndex);
        window->initialStatusTextureY = textureRect->y;
        window->initialStatusTextureHeight = textureRect->height;
        p2 = UiElement_FindById(window->f24, variantElements->faceDrawElementId);
        UiElement_SetDrawCallback(p2, UiWindow_DrawUnitFaceTexture, window, (window->layoutVariantIndex == 0 ? 2 : 3) & 0xff);
        UiElement_SetVisibleWithChildren(UiElement_FindById(window->f24, variantElements->h4), 0);
        p2 = UiElement_FindById(window->f24, variantElements->h6);
        p2->f8 |= 0x40000000;
        UiText_Clear(UiElement_FindById(window->f24, variantElements->textElementId));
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
        variantElements = (UiUnitFaceTextVariantElementIdsView *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + window->layoutVariantIndex * 0x32);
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
                        textElement = UiElement_FindById(window->f24, variantElements->textElementId);
                        if (gUiWindowSharedTextChoiceAndSequenceStorage != -1) {
                            ((Part3 *)textElement)->f27 = 1;
                            ((Part3 *)textElement)->f18 = gUiWindowSharedTextChoiceAndSequenceStorage;
                            UiText_SetMessage(textElement, window->messageId, 0);
                        } else {
                            ((Part3 *)textElement)->f27 = 0;
                            UiText_SetMessage(textElement, window->messageId, 0);
                        }
                        textElement->f8_27 = (window->f98_4 != 0);
                        switch (window->textAlignmentMode) {
                        case 0:
                            break;
                        case 1:
                            textAlignmentEnabled = 1;
                            break;
                        case 2:
                            if (Msg_MeasureMaxLineWidth(window->messageId, 0) > textElement->f10) textAlignmentEnabled = 1;
                            break;
                        }
                        UiText_SetAlignment(textElement, textAlignmentEnabled != 0);
                    }
                } else {
                    window->faceTextRefreshPending = 0;
                }
            }
            if (window->unitHandle != 0) {
                BB = 0;
                if (window->f98_5 == 0) {
                    rr = Unit_PassesEquippedItemAbilityGroupAvailabilityGate(window->unitHandle);
                    if (rr != 0) BB = 1;
                }
                if (BB != 0) {
                    window->paletteCycleFrame = window->paletteCycleFrame + 1;
                    if (window->paletteCycleFrame == 0x40) window->paletteCycleFrame = 0;
                }
            }
        }
        break;
    case 10:
        if (window->unitHandle != 0) {
            p2 = (UiUnitFaceTextImageView *)((u8 *)gUiWindowUnitFaceTextVariantElementIds + window->layoutVariantIndex * 0x32);
            p2 = UiElement_FindById(window->f24, ((UiUnitFaceTextVariantElementIdsView *)p2)->statusImageElementId);
            UiTexture_GetRect(p2->texture, p2->textureRectIndex);
            BB = 0;
            if (window->f98_5 == 0) {
                rr = Unit_PassesEquippedItemAbilityGroupAvailabilityGate(window->unitHandle);
                if (rr != 0) BB = 1;
            }
            if (BB != 0) {
                UiImage_SetPaletteIndex(p2, gUiWindowUnitFaceTextPaletteCycle[(u32)window->paletteCycleFrame >> 3]);
            } else {
                UiImage_SetPaletteIndex(p2, 1);
            }
        }
        break;
    case 4:
        window->windowState = 5;
        break;
    case 6:
        UiWindow_ClearFaceAndText(window);
        window->f98_7 = 1;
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
