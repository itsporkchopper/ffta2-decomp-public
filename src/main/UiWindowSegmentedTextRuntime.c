#include "event_message_task.h"
#include "ui_segmented_page_descriptors.h"
#include "ui_object.h"
#include "ui_transition_preset.h"
#include "entry_data.h"

typedef struct {
    u8 pad00[0x80];
    u32 unitAddress;
    u16 menuEntryIndex;
    u16 menuEntryDefinitionIndex;
    u8 primaryFormatKind;
    u8 secondaryFormatKind;
    u8 pad8a[2];
    s32 useVariantOneDescriptors : 1;
    u8 pageCount;
    u8 pageIndex;
    u8 variantRecordIndex;
    u8 textVariantSelector;
    u16 advancePollCount;
    u16 automaticAdvancePollThreshold;
    u16 minimumAdvancePollCount;
    u16 advanceButtonMask;
    u32 sequenceControlFlags;
    u8 formattedTextBuffer[0x80];
    u32 textRequestId;
    u32 resourceLoadObject;
} UiWindowSegmentedPageHost;

typedef struct { u8 segmentAssemblyBuffer[0x3e]; u8 secondSegmentBuffer[0x3e]; } UiWindowSegmentedTextScratchBuffers;

typedef struct {
    u8 pad00[0x7c];
    u32 requestOwnerAddress;
    u8 requestKind;
    u8 pad81[0x22];
    u8 requestState;
    u8 pada4[4];
    u32 requestFlags;
    u8 padac[8];
    s32 firstVariantGroupSelected;
    u8 padb8[0x20];
    u32 resourceLoadObjectAddress;
    UiTextureCacheEntry *pairedRectTexture;
} UiSegmentedTextRequestWindowView;

typedef struct { u32 pad[2]; u32 flagsWord; } UiSegmentedVariantElementPrefixView;
typedef struct { s32 messageId; u8 *payload; u32 layoutResourceAddress; } UiSegmentedTextMessage;
typedef struct { u8 pad[0x18]; u32 segmentedTextAddress; u32 textVariantIndex; u8 pad2[8]; u32 choiceFaceLoadParametersAddress; u32 requestOwnerAddress; } UiSegmentedTextRequestParametersView;
typedef struct { s32 b0:1; s32 advanceRequested:1; s32 pad:5; s32 showPending:1; s32 resourceLoadReady:1; } UiSegmentedTextRequestFlagView;
typedef struct { u8 resourceType; u8 allocationHeapId; u8 pad[2]; void *parameters; } UiSegmentedFaceLoadDescriptor;
typedef struct {
    s32 f0;
    u32 pad4;
    s32 faceLoadEnabled;
    s32 fc;
    u8 b10;
    u8 pad11[3];
    u32 b14 : 1;
    u32 rest : 31;
    u32 segmentedTextAddress;
    u32 textVariantIndex;
    u16 h20;
    u16 pad22;
    u32 pad24;
    void *faceLoadParameters;
    void *callbackHost;
} UiSegmentedPageRequestParametersView;
typedef struct { u8 unitReferenceKind; u8 faceTextureFlag; u8 pad[2]; u32 unitReference; } SegmentedPageFaceLoadParametersView;

extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 Unit_GetProperty(u32, u32);
extern void *Msg_GetString(u32, u32, u32);
extern u32 Text_GetSizeWithTerminator(void *);
extern void Text_Concat(void *, void *, void *);
extern s32 Text_GetLineLength(void *);
extern u8 Text_MakeControlCode(u32);
extern u8 Text_MakeControlArgument(u32, u32);
extern s32 Text_ConcatFirstSegments(void *, void *, void *);
extern struct {
    u8 bytesBeforeElementIds[0x42];
    u16 elementIds[6];
} gUiWindowSegmentedTextVariantElementIdLookupBase;
extern void *UiElement_FindById(void *elementStorage, u32 elementId);
extern void UiElement_SetVisibleWithChildren(UiSegmentedVariantElementPrefixView *element, u32 visible);
extern void UiText_SetPaletteIndex(UiSegmentedVariantElementPrefixView *textElement, u8 paletteIndex);
extern void UiText_SetString(UiSegmentedVariantElementPrefixView *textElement, u32 encodedTextAddress, u32 textAux);
extern u32 Text_GetNextSegment(u32 encodedTextAddress);
extern void UiTexture_DrawPairedRectList(UiTextureCacheEntry *texture, u32 x, u32 y, u32 depthValue, u32 unused, u32 renderContextAddress);
extern void UiElement_SetDrawCallback(void *element, void *drawCallback, void *callbackData, s32 callbackFlags);
extern const UiTransitionPreset gUiWindowSegmentedTextTransitionPreset;
struct UiWindowResetRequestStatePrefixView;
extern void UiWindow_ResetRequestState(struct UiWindowResetRequestStatePrefixView *requestWindow);
extern void MI_CpuCopy8(void *src, void *dst, u32 byteCount);
extern u32 ResourceLoad_Start(UiSegmentedFaceLoadDescriptor *loadDescriptors, s32 descriptorCount, void *completionReceiver);
extern UiLayoutHeader *UiElements_BuildFromLayout(void *elementStorage, u32 layoutResourceAddress, s32 layoutId, void *parentObject);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ConfigureTransitions(void *object, void *transitionDescriptors);
extern void UiObj_SetVisible(void *object, s32 visible);
extern void Sound_PlayMenuExtEffect(s32 sequenceId);
extern void UiObj_ShowTree(UiSegmentedTextRequestWindowView *object);
extern void UiObj_HideTree(UiSegmentedTextRequestWindowView *object);
extern void ResourceLoad_RequestDestroy(u32 resourceLoadObjectAddress);
extern u32 UiObj_Create(s32 existingObjectAddress, s32 objectByteCount, void *messageHandler, void *initializationMessage);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 resourceLoadObject, u32 resourceKey);
extern void SndPlayer_Start(void *soundPlayer, u32 sequenceId);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 entryIndex);

#define APP(bp, h, idv) \
    { \
        v = idv; \
        x = Msg_GetString(h, 0, 0); \
        v = (u32)Msg_GetString(v, 0, 0); \
        m = Text_GetSizeWithTerminator(x); \
        if (m + Text_GetSizeWithTerminator((void *)v) > 0x3e) return 0; \
        Text_Concat(bp, x, (void *)v); \
        v = Text_GetLineLength(bp); \
        (bp)[v] = Text_MakeControlCode(0); \
        ((bp) + 1)[v] = Text_MakeControlArgument(0, 0); \
        ((bp) + 2)[v] = 0; \
    }
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 UiWindow_FormatSegmentedTextPage(UiWindowSegmentedPageHost *pageState)
{
    MenuEntryDefinition *c;
    u32 v;
    const UiWindowSegmentedPageDescriptorView *pageDescriptor;
    void *x;
    u32 m;
    UiWindowSegmentedTextScratchBuffers segmentBuffers;
    u8 *finalSegmentBuffer;
    s32 formatSelector;
    s32 useAlternateTextVariantGroup;
    u32 pageIndex;
    MI_CpuFill8(&segmentBuffers, 0, 0x7c);
    pageState->textVariantSelector = 0;
    c = SystemData_GetMenuEntryDefinition(pageState->menuEntryDefinitionIndex);
    pageIndex = pageState->pageIndex;
    if (pageIndex >= 2) return 0;
    if (pageState->useVariantOneDescriptors != 0) pageDescriptor = &gUiWindowSegmentedPageVariantOneRecordPrefix.pageVariants[pageState->variantRecordIndex].pageDescriptors[pageIndex]; else pageDescriptor = &gUiWindowSegmentedPageVariantZeroRecordPrefix[pageState->variantRecordIndex].pageDescriptors[pageIndex];
    switch (pageDescriptor->firstSegmentValueSource) {
    case 0:
        APP(segmentBuffers.segmentAssemblyBuffer, pageDescriptor->firstSegmentPrefixMessageId, (u16)Unit_GetProperty(pageState->unitAddress, 9))
        break;
    case 1:
        APP(segmentBuffers.segmentAssemblyBuffer, pageDescriptor->firstSegmentPrefixMessageId, (u16)(pageState->menuEntryIndex + 0x1770))
        break;
    case 2:
        segmentBuffers.segmentAssemblyBuffer[0] = 0;
        break;
    default:
        return 0;
    }
    switch (pageDescriptor->secondSegmentValueSource) {
    case 0:
        APP(segmentBuffers.secondSegmentBuffer, pageDescriptor->secondSegmentPrefixMessageId, (u16)(pageState->menuEntryIndex + 0x1770))
        break;
    case 1:
        APP(segmentBuffers.secondSegmentBuffer, pageDescriptor->secondSegmentPrefixMessageId, (u16)(c->locationNodeId + 0x1388))
        break;
    default:
        return 0;
    }
    Text_GetSizeWithTerminator(segmentBuffers.secondSegmentBuffer);
    Text_GetSizeWithTerminator(segmentBuffers.segmentAssemblyBuffer);
    c = (MenuEntryDefinition *)Text_ConcatFirstSegments(pageState->formattedTextBuffer, segmentBuffers.segmentAssemblyBuffer, segmentBuffers.secondSegmentBuffer);
    MI_CpuFill8(&segmentBuffers, 0, 0x7c);
    switch (pageDescriptor->formatKindSource) {
    case 0: formatSelector = pageState->primaryFormatKind; break;
    case 1: formatSelector = pageState->secondaryFormatKind; break;
    default: return 0;
    }
    useAlternateTextVariantGroup = 0;
    switch (formatSelector) {
    case 2: formatSelector = 0; break;
    case 3: formatSelector = 1; break;
    case 4: formatSelector = 4; useAlternateTextVariantGroup = 1; break;
    case 5: formatSelector = 3; useAlternateTextVariantGroup = 1; break;
    case 6: formatSelector = 2; useAlternateTextVariantGroup = 1; break;
    default: return 0;
    }
    switch (pageDescriptor->textVariantGroup) {
    case 1:
        if (useAlternateTextVariantGroup == 0) pageState->textVariantSelector = 1; else pageState->textVariantSelector = 4;
        break;
    case 2:
        if (useAlternateTextVariantGroup == 0) pageState->textVariantSelector = 2; else pageState->textVariantSelector = 5;
        break;
    case 3:
        if (useAlternateTextVariantGroup == 0) pageState->textVariantSelector = 0; else pageState->textVariantSelector = 3;
        break;
    }
    {
        x = Msg_GetString(pageDescriptor->finalSegmentPrefixMessageId, 0, 0);
        v = (u32)Msg_GetString((u16)(pageDescriptor->finalSegmentMessageIdBase + formatSelector), 0, 0);
        m = Text_GetSizeWithTerminator(x);
        if (m + Text_GetSizeWithTerminator((void *)v) > 0x3e) return 0;
        Text_Concat(segmentBuffers.segmentAssemblyBuffer, x, (void *)v);
        v = Text_GetLineLength(segmentBuffers.segmentAssemblyBuffer);
        (segmentBuffers.segmentAssemblyBuffer)[v] = Text_MakeControlCode(9);
        ((segmentBuffers.segmentAssemblyBuffer) + 1)[v] = Text_MakeControlArgument(9, 0);
        ((segmentBuffers.segmentAssemblyBuffer) + 2)[v] = Text_MakeControlCode(1);
        ((segmentBuffers.segmentAssemblyBuffer) + 3)[v] = Text_MakeControlArgument(1, 0);
        ((segmentBuffers.segmentAssemblyBuffer) + 4)[v] = 0;
    }
    finalSegmentBuffer = segmentBuffers.segmentAssemblyBuffer;
    if (Text_GetSizeWithTerminator(pageState->formattedTextBuffer) + Text_GetSizeWithTerminator(finalSegmentBuffer) > 0x80) return 0;
    Text_ConcatFirstSegments(pageState->formattedTextBuffer + ((s32)c - 1), pageState->formattedTextBuffer + ((s32)c - 1), finalSegmentBuffer);
    return 1;
}
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
#undef APP

void UiWindow_SetSegmentedTextVariant(UiSegmentedTextRequestWindowView *requestWindow, u32 segmentedTextAddress, u32 textVariantIndex)
{
    s32 firstVariantGroupSelected = 0;
    s32 variantElementIndex;
    u32 selectedVariantElementId;
    UiSegmentedVariantElementPrefixView *firstVariantGroupRoot, *secondVariantGroupRoot, *element, *textElement;
    u16 variantElementIds[6];
    u32 secondSegmentAddress, thirdSegmentAddress;
    firstVariantGroupRoot = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0);
    secondVariantGroupRoot = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x12);
    variantElementIds[0] = gUiWindowSegmentedTextVariantElementIdLookupBase.elementIds[0];
    variantElementIds[1] = gUiWindowSegmentedTextVariantElementIdLookupBase.elementIds[1];
    variantElementIds[2] = gUiWindowSegmentedTextVariantElementIdLookupBase.elementIds[2];
    variantElementIds[3] = gUiWindowSegmentedTextVariantElementIdLookupBase.elementIds[3];
    variantElementIds[4] = gUiWindowSegmentedTextVariantElementIdLookupBase.elementIds[4];
    variantElementIds[5] = gUiWindowSegmentedTextVariantElementIdLookupBase.elementIds[5];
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
        element = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, variantElementId);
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
        element = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x35);
        UiText_SetPaletteIndex(element, textPaletteIndex);
        UiText_SetString(element, segmentedTextAddress, 0);
        element->flagsWord |= 0x400000;
        textElement = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x36);
        secondSegmentAddress = Text_GetNextSegment(segmentedTextAddress);
        UiText_SetPaletteIndex(textElement, textPaletteIndex);
        UiText_SetString(textElement, secondSegmentAddress, 0);
        textElement->flagsWord |= 0x400000;
        textElement = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x37);
        thirdSegmentAddress = Text_GetNextSegment(secondSegmentAddress);
        UiText_SetPaletteIndex(textElement, textPaletteIndex);
        UiText_SetString(textElement, thirdSegmentAddress, 0);
        textElement->flagsWord |= 0x400000;
        textElement = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x38);
        UiText_SetPaletteIndex(textElement, textPaletteIndex);
        UiText_SetString(textElement, 0, 0);
        textElement->flagsWord |= 0x400000;
    } else {
        element = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x35);
        UiText_SetString(element, 0, 0);
        element->flagsWord &= ~0x400000;
        element = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x36);
        UiText_SetString(element, 0, 0);
        element->flagsWord &= ~0x400000;
        element = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x37);
        UiText_SetString(element, 0, 0);
        element->flagsWord &= ~0x400000;
        element = UiElement_FindById(&((UiObj *)requestWindow)->elementStorage, 0x38);
        UiText_SetString(element, 0, 0);
        element->flagsWord &= ~0x400000;
    }
}

void UiObj_DrawPairedRectList(UiSegmentedTextRequestWindowView *object, u32 x, u32 y, u32 depthValue, u32 callbackElement, u32 renderContextAddress)
{
    UiTextureCacheEntry *texture;
    if (object == 0 || (texture = object->pairedRectTexture) == 0) return;
    texture->flags &= ~0x8000;
    UiTexture_DrawPairedRectList(object->pairedRectTexture, x, y, depthValue, callbackElement, renderContextAddress);
}

void UiObj_InstallPairedRectListDrawCallback(UiSegmentedTextRequestWindowView *object)
{
    void *callbackElement = UiElement_FindById(&((UiObj *)object)->elementStorage, 0x22);
    object->pairedRectTexture = EventScript_GetChoiceFaceTexture();
    UiElement_SetDrawCallback(callbackElement, (void *)UiObj_DrawPairedRectList, object, 2);
}

s32 UiWindow_HandleSegmentedTextRequest(UiSegmentedTextRequestWindowView *window, UiSegmentedTextMessage *message)
{
    UiTransitionPreset transitionPreset;
    UiSegmentedFaceLoadDescriptor faceLoadDescriptor;
    UiSegmentedTextRequestParametersView *requestParameters;
    UiLayoutHeader *layoutHeader;
    u32 layoutResourceAddress;
    u32 f;
    switch (message->messageId) {
    case 1:
        requestParameters = (UiSegmentedTextRequestParametersView *)message->payload;
        UiWindow_ResetRequestState((struct UiWindowResetRequestStatePrefixView *)window);
        MI_CpuCopy8(requestParameters, (u8 *)window + 0xc0, 0x18);
        window->requestKind = 0x85;
        window->requestOwnerAddress = requestParameters->requestOwnerAddress;
        if (*(u32 *)((u8 *)window + 0xc8) != 0) {
            MI_CpuCopy8((void *)requestParameters->choiceFaceLoadParametersAddress, (u8 *)window + 0xb8, 8);
            faceLoadDescriptor.resourceType = 5;
            faceLoadDescriptor.allocationHeapId = 0xff;
            faceLoadDescriptor.parameters = (u8 *)window + 0xb8;
            window->resourceLoadObjectAddress = ResourceLoad_Start(&faceLoadDescriptor, 1, window);
        } else {
            window->resourceLoadObjectAddress = 0;
            window->requestFlags |= 0x100;
        }
        layoutResourceAddress = message->layoutResourceAddress;
        if (window == 0) layoutHeader = 0;
        else layoutHeader = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutResourceAddress, 0, window);
        UiWindow_SetSegmentedTextVariant(window, requestParameters->segmentedTextAddress, requestParameters->textVariantIndex);
        UiObj_SetRect(window, layoutHeader->originX, layoutHeader->originY, layoutHeader->width, layoutHeader->height);
        transitionPreset = gUiWindowSegmentedTextTransitionPreset;
        UiObj_ConfigureTransitions(window, &transitionPreset);
        UiObj_SetVisible(window, 0);
        window->requestFlags |= 0x80;
        break;
    case 7:
        UiObj_InstallPairedRectListDrawCallback(window);
        window->requestFlags |= 0x100;
        break;
    case 5:
        window->requestState = 2;
        break;
    case 8:
        if (((UiSegmentedTextRequestFlagView *)&window->requestFlags)->showPending) {
            if (((UiSegmentedTextRequestFlagView *)&window->requestFlags)->resourceLoadReady == 0) break;
            Sound_PlayMenuExtEffect(window->firstVariantGroupSelected != 0 ? 0x16 : 0x17);
            UiObj_ShowTree(window);
            window->requestFlags &= ~0x80;
        }
        if (window->requestState == 2 && ((UiSegmentedTextRequestFlagView *)&window->requestFlags)->advanceRequested) {
            UiObj_HideTree(window);
            window->requestState = 3;
        }
        break;
    case 6:
        window->requestState = 0x80;
        break;
    case 2:
        if (window->resourceLoadObjectAddress != 0) {
            ResourceLoad_RequestDestroy(window->resourceLoadObjectAddress);
            window->resourceLoadObjectAddress = 0;
        }
        break;
    }
    return 0;
}

u32 UiWindow_CreateSegmentedTextRequest(u32 requestParametersAddress, u32 layoutResourceAddress)
{
    struct { u32 x; u32 requestParametersAddress; u32 layoutResourceAddress; } initializationMessage;
    initializationMessage.requestParametersAddress = requestParametersAddress;
    initializationMessage.layoutResourceAddress = layoutResourceAddress;
    return UiObj_Create(0, 0xe0, (void *)UiWindow_HandleSegmentedTextRequest, &initializationMessage);
}

void UiWindow_CreateSegmentedPageRequest(UiWindowSegmentedPageHost *pageHost, u32 layoutResourceAddress)
{
    UiSegmentedPageRequestParametersView requestParameters;
    SegmentedPageFaceLoadParametersView faceLoadParameters;
    const u8 *tab;
    MI_CpuFill8(&requestParameters, 0, 0x30);
    MI_CpuFill8(&requestParameters, 0, 0x18);
    requestParameters.f0 = 2;
    requestParameters.faceLoadEnabled = 1;
    requestParameters.b14 = 1;
    requestParameters.fc = 1;
    requestParameters.b10 = 0xf8;
    if (UiWindow_FormatSegmentedTextPage(pageHost) != 0) {
        requestParameters.segmentedTextAddress = (u32)pageHost + 0xa0;
        requestParameters.textVariantIndex = pageHost->textVariantSelector;
    } else {
        requestParameters.h20 = 0xbf68;
        requestParameters.textVariantIndex = 0;
    }
    requestParameters.callbackHost = pageHost;
    if (pageHost->unitAddress == 0) {
        requestParameters.faceLoadEnabled = 0;
    } else {
        faceLoadParameters.unitReferenceKind = 1;
        faceLoadParameters.faceTextureFlag = 0;
        faceLoadParameters.unitReference = pageHost->unitAddress;
        requestParameters.faceLoadParameters = &faceLoadParameters;
    }
    pageHost->textRequestId = UiWindow_CreateSegmentedTextRequest((u32)&requestParameters, layoutResourceAddress);
    if (pageHost->useVariantOneDescriptors != 0) {
        pageHost->pageCount = gUiWindowSegmentedPageVariantOneRecordPrefix.pageVariants[pageHost->variantRecordIndex].pageCount;
    } else {
        pageHost->pageCount = gUiWindowSegmentedPageVariantZeroRecordPrefix[pageHost->variantRecordIndex].pageCount;
    }
    pageHost->pageIndex = 0;
    pageHost->advancePollCount = 0;
    pageHost->automaticAdvancePollThreshold = 0;
    pageHost->minimumAdvancePollCount = 0x14;
    pageHost->advanceButtonMask = 3;
    if (((s32)(pageHost->sequenceControlFlags << 31) >> 31) == 0) return;
    if (pageHost->pageCount != 1) return;
    SndPlayer_Start(ResourceLoad_GetSoundPlayerByKey(pageHost->resourceLoadObject, 0x2e), 0);
    MenuWidget_ApplyEntryStateFourteenTransition(pageHost->menuEntryIndex);
    pageHost->minimumAdvancePollCount = 0x3c;
}
