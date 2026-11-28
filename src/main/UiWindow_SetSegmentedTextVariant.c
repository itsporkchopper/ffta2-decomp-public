#include "types.h"
typedef struct { u32 pad[2]; u32 f8; } UiSegmentedVariantElementPrefixView;
typedef struct { u8 pad[0x80]; u8 requestKind; u8 pad2[0x33]; s32 firstVariantGroupSelected; } UiSegmentedVariantRequestPrefixView;
extern struct { u8 pad[0x42]; u16 h[6]; } gUiWindowSegmentedTextVariantElementIdLookupBase;
extern UiSegmentedVariantElementPrefixView *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(UiSegmentedVariantElementPrefixView *element, u32 visible);
extern void UiText_SetPaletteIndex(UiSegmentedVariantElementPrefixView *textElement, u8 paletteIndex);
extern void UiText_SetString(UiSegmentedVariantElementPrefixView *textElement, u32 encodedTextAddress, u32 b);
extern u32 Text_GetNextSegment(u32 encodedTextAddress);
void UiWindow_SetSegmentedTextVariant(UiSegmentedVariantRequestPrefixView *requestWindow, u32 segmentedTextAddress, u32 textVariantIndex)
{
    s32 firstVariantGroupSelected = 0;
    s32 variantElementIndex;
    u32 selectedVariantElementId;
    UiSegmentedVariantElementPrefixView *firstVariantGroupRoot, *secondVariantGroupRoot, *element, *textElement;
    u16 variantElementIds[6];
    u32 secondSegmentAddress, thirdSegmentAddress;
    firstVariantGroupRoot = UiElement_FindById((u8 *)requestWindow + 0x24, 0);
    secondVariantGroupRoot = UiElement_FindById((u8 *)requestWindow + 0x24, 0x12);
    variantElementIds[0] = gUiWindowSegmentedTextVariantElementIdLookupBase.h[0];
    variantElementIds[1] = gUiWindowSegmentedTextVariantElementIdLookupBase.h[1];
    variantElementIds[2] = gUiWindowSegmentedTextVariantElementIdLookupBase.h[2];
    variantElementIds[3] = gUiWindowSegmentedTextVariantElementIdLookupBase.h[3];
    variantElementIds[4] = gUiWindowSegmentedTextVariantElementIdLookupBase.h[4];
    variantElementIds[5] = gUiWindowSegmentedTextVariantElementIdLookupBase.h[5];
    selectedVariantElementId = 0;
    if (requestWindow->requestKind != 0x85) return;
    switch (textVariantIndex) {
    case 0: firstVariantGroupSelected = 1; selectedVariantElementId = 0x23; break;
    case 1: firstVariantGroupSelected = 1; selectedVariantElementId = 0x26; break;
    case 2: firstVariantGroupSelected = 1; selectedVariantElementId = 0x29; break;
    case 3: selectedVariantElementId = 0x2c; break;
    case 4: selectedVariantElementId = 0x2f; break;
    case 5: selectedVariantElementId = 0x32; break;
    }
    variantElementIndex = 0;
    goto c;
b:
    {
        u32 variantElementId = variantElementIds[variantElementIndex];
        element = UiElement_FindById((u8 *)requestWindow + 0x24, variantElementId);
        if (selectedVariantElementId == variantElementId) UiElement_SetVisibleWithChildren(element, 1);
        else UiElement_SetVisibleWithChildren(element, 0);
        variantElementIndex++;
    }
c:
    if (variantElementIndex < 6) goto b;
    if (firstVariantGroupSelected != 0) {
        UiElement_SetVisibleWithChildren(secondVariantGroupRoot, 0);
        UiElement_SetVisibleWithChildren(firstVariantGroupRoot, 1);
    } else {
        UiElement_SetVisibleWithChildren(secondVariantGroupRoot, 1);
        UiElement_SetVisibleWithChildren(firstVariantGroupRoot, 0);
    }
    requestWindow->firstVariantGroupSelected = firstVariantGroupSelected;
    if (segmentedTextAddress != 0) {
        u32 textPaletteIndex = firstVariantGroupSelected != 0 ? 0x12 : 0x13;
        element = UiElement_FindById((u8 *)requestWindow + 0x24, 0x35);
        UiText_SetPaletteIndex(element, textPaletteIndex);
        UiText_SetString(element, segmentedTextAddress, 0);
        element->f8 |= 0x400000;
        textElement = UiElement_FindById((u8 *)requestWindow + 0x24, 0x36);
        secondSegmentAddress = Text_GetNextSegment(segmentedTextAddress);
        UiText_SetPaletteIndex(textElement, textPaletteIndex);
        UiText_SetString(textElement, secondSegmentAddress, 0);
        textElement->f8 |= 0x400000;
        textElement = UiElement_FindById((u8 *)requestWindow + 0x24, 0x37);
        thirdSegmentAddress = Text_GetNextSegment(secondSegmentAddress);
        UiText_SetPaletteIndex(textElement, textPaletteIndex);
        UiText_SetString(textElement, thirdSegmentAddress, 0);
        textElement->f8 |= 0x400000;
        textElement = UiElement_FindById((u8 *)requestWindow + 0x24, 0x38);
        UiText_SetPaletteIndex(textElement, textPaletteIndex);
        UiText_SetString(textElement, 0, 0);
        textElement->f8 |= 0x400000;
    } else {
        element = UiElement_FindById((u8 *)requestWindow + 0x24, 0x35);
        UiText_SetString(element, 0, 0);
        element->f8 &= ~0x400000;
        element = UiElement_FindById((u8 *)requestWindow + 0x24, 0x36);
        UiText_SetString(element, 0, 0);
        element->f8 &= ~0x400000;
        element = UiElement_FindById((u8 *)requestWindow + 0x24, 0x37);
        UiText_SetString(element, 0, 0);
        element->f8 &= ~0x400000;
        element = UiElement_FindById((u8 *)requestWindow + 0x24, 0x38);
        UiText_SetString(element, 0, 0);
        element->f8 &= ~0x400000;
    }
}
