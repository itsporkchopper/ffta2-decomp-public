#include "types.h"
typedef struct { s32 finalPageEffect : 1; s32 b1 : 1; } UiSegmentedPageAdvanceControlBitsView;
typedef struct {
    u8 pad0[0x84];
    u16 menuEntryIndex;
    u8 pad86[10];
    u8 pageCount;
    u8 pageIndex;
    u8 textSequenceKind;
    u8 textVariantSelector;
    u16 advancePollCount;
    u16 automaticAdvancePollThreshold;
    u16 minimumAdvancePollCount;
    u16 advanceButtonMask;
    UiSegmentedPageAdvanceControlBitsView sequenceControlFlags;
    u8 formattedTextBuffer[0x80];
    u32 textRequestAddress;
    u32 resourceLoadObjectAddress;
} UiSegmentedPageAdvanceHostPrefixView;
extern s32 UiWindow_FormatSegmentedTextPage(UiSegmentedPageAdvanceHostPrefixView *pageHost);
extern void UiWindow_SetSegmentedTextVariant(u32 requestWindowAddress, void *segmentedText, u32 textVariantIndex);
extern void *ResourceLoad_GetPayloadByIndex(u32 resourceLoadObjectAddress, u32 payloadIndex);
extern void SndPlayer_Start(void *soundPlayer, u32 sequenceId);
extern void MenuWidget_ApplyEntryStateFourteenTransition(u32 entryId);
u32 UiWindow_AdvanceSegmentedTextPage(UiSegmentedPageAdvanceHostPrefixView *pageHost)
{
    pageHost->pageIndex++;
    if (pageHost->pageIndex >= pageHost->pageCount) return 0;
    UiWindow_FormatSegmentedTextPage(pageHost);
    UiWindow_SetSegmentedTextVariant(pageHost->textRequestAddress, (u8 *)pageHost + 0xa0, pageHost->textVariantSelector);
    pageHost->advancePollCount = 0;
    pageHost->automaticAdvancePollThreshold = 0;
    pageHost->minimumAdvancePollCount = 0x14;
    pageHost->advanceButtonMask = 3;
    if (pageHost->sequenceControlFlags.finalPageEffect != 0 && pageHost->pageIndex == pageHost->pageCount - 1) {
        SndPlayer_Start(ResourceLoad_GetPayloadByIndex(pageHost->resourceLoadObjectAddress, 0)
, 0);
        MenuWidget_ApplyEntryStateFourteenTransition(pageHost->menuEntryIndex);
        pageHost->minimumAdvancePollCount = 0x3c;
    }
    return 1;
}
