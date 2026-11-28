#include "types.h"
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
typedef struct {
    u8 pad0[0x80];
    u32 unitAddress;
    u16 menuEntryIndex;
    u8 pad86[6];
    u32 descriptorVariantFlags;
    u8 pageCount;
    u8 pageIndex;
    u8 variantRecordIndex;
    u8 textVariantSelector;
    u16 advancePollCount;
    u16 automaticAdvancePollThreshold;
    u16 minimumAdvancePollCount;
    u16 advanceButtonMask;
    u32 sequenceControlFlags;
    u8 pada0[0x80];
    u32 textRequestId;
    u32 resourceLoadObject;
} UiSegmentedPageRequestHostPrefixView;
extern const u8 gUiWindowSegmentedPageVariantOneRecordPrefix[];
extern const u8 gUiWindowSegmentedPageVariantZeroRecordPrefix[];
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern s32 UiWindow_FormatSegmentedTextPage(UiSegmentedPageRequestHostPrefixView *pageHost);
extern u32 UiWindow_CreateSegmentedTextRequest(UiSegmentedPageRequestParametersView *requestParameters, u32 layoutResourceAddress);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 resourceLoadObject, u32 resourceKey);
extern void SndPlayer_Start(void *soundPlayer, u32 sequenceId);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 entryIndex);
void UiWindow_CreateSegmentedPageRequest(UiSegmentedPageRequestHostPrefixView *pageHost, u32 layoutResourceAddress)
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
    pageHost->textRequestId = UiWindow_CreateSegmentedTextRequest(&requestParameters, layoutResourceAddress);
    if (((s32)(pageHost->descriptorVariantFlags << 31) >> 31) != 0) {
        pageHost->pageCount = gUiWindowSegmentedPageVariantOneRecordPrefix[pageHost->variantRecordIndex * 30];
    } else {
        pageHost->pageCount = gUiWindowSegmentedPageVariantZeroRecordPrefix[pageHost->variantRecordIndex * 30];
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
