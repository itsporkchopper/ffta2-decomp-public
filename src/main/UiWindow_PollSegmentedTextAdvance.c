#include "pad.h"
typedef struct { s32 lastPageSoundEnabled : 1; s32 soundFadeOutStarted : 1; } UiSegmentedPageAdvanceControlBitsView;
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
    u8 pada0[0x80];
    u32 textRequestAddress;
    u32 resourceLoadObjectAddress;
} UiSegmentedPageAdvanceHostPrefixView;

extern u32 Touch_GetFlags(void);
extern s32 Touch_GetPos(u8 *touchXOut, u8 *touchYOut);
extern void *ResourceLoad_GetSoundPlayerByKey(u32 group, u32 key);
extern void SndPlayer_FadeVolume(void *player, u32 fadeStepCount, u32 targetVolumePercent);
s32 UiWindow_PollSegmentedTextAdvance(UiSegmentedPageAdvanceHostPrefixView *pageHost)
{
    u8 touchPosition[2];
    u32 touchFlags, advanceInputMask;
    if (pageHost->advancePollCount < 0xffff) pageHost->advancePollCount++;
    if (pageHost->automaticAdvancePollThreshold != 0 && pageHost->advancePollCount >= pageHost->automaticAdvancePollThreshold) return 1;
    if (pageHost->sequenceControlFlags.soundFadeOutStarted != 0) return 0;
    if (pageHost->advanceButtonMask == 0) return 0;
    if (pageHost->minimumAdvancePollCount != 0 && pageHost->advancePollCount < pageHost->minimumAdvancePollCount) return 0;
    advanceInputMask = Pad_GetPressed();
    touchFlags = Touch_GetFlags();
    if (Touch_GetPos(&touchPosition[1], &touchPosition[0]) != 0) {
        if (touchFlags & 2) advanceInputMask = pageHost->advanceButtonMask;
    }
    if ((advanceInputMask & pageHost->advanceButtonMask) == 0) return 0;
    if (pageHost->pageIndex < pageHost->pageCount - 1) return 1;
    if (pageHost->sequenceControlFlags.lastPageSoundEnabled == 0) return 1;
    if (pageHost->advancePollCount >= 0xf0) return 1;
    SndPlayer_FadeVolume(ResourceLoad_GetSoundPlayerByKey(pageHost->resourceLoadObjectAddress, 0x2e), 0x1e, 0);
    pageHost->automaticAdvancePollThreshold = 0x22;
    pageHost->advancePollCount = 0;
    *(u32 *)&pageHost->sequenceControlFlags |= 2;
    return 0;
}
