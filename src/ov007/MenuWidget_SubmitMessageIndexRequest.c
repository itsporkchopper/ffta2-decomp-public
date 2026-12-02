#include "types.h"
typedef struct {
    u32 f0, configuredWidthMode, configuredTransitionMode, placementAnchorMode, configuredFrameStyle;
    s16 f14, placementOffsetY, configuredWidthPixels;
    u8 visibleRowCount, initialChoiceIndex;
    u32 f1c, primaryTitleSelector, secondaryTitleSelector;
    u8 pad[0x48 - 0x28];
    u32 g0 : 1;
    u32 g1 : 1;
    u32 confirmationSoundsSuppressed : 1;
    u32 g3 : 1;
    u32 outsideTouchCancelDisabled : 1;
    u32 gpad : 27;
    u16 choiceCount;
    u8 textPanelId;
    u8 b4f;
    u32 host;
} MenuWidgetMessageIndexRequestStorage;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern u32 UiWindow_CreateChoiceRequest(u32 requestCreationData);
struct UiRequestOpenStatePrefixView;
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);

u32 MenuWidget_SubmitMessageIndexRequest(u32 host, u32 mode, u16 choiceCount)
{
    MenuWidgetMessageIndexRequestStorage requestStorage;
    u32 indexRequest;
    MI_CpuFill8(&requestStorage, 0, 0x54);
    requestStorage.host = host;
    requestStorage.choiceCount = choiceCount;
    requestStorage.textPanelId = 0x20;
    MI_CpuFill8(&requestStorage, 0, 0x4c);
    requestStorage.secondaryTitleSelector = 0;
    requestStorage.configuredWidthMode = 3;
    requestStorage.configuredTransitionMode = 3;
    requestStorage.configuredFrameStyle = 2;
    requestStorage.placementAnchorMode = 0;
    requestStorage.placementOffsetY = 3;
    requestStorage.visibleRowCount = 6;
    requestStorage.primaryTitleSelector = 0;
    requestStorage.initialChoiceIndex = 0;
    requestStorage.g1 = 1;
    requestStorage.confirmationSoundsSuppressed = 1;
    requestStorage.outsideTouchCancelDisabled = 1;
    switch (mode) {
    case 0:
        requestStorage.configuredWidthPixels = 0x90;
        break;
    case 1:
        requestStorage.configuredWidthPixels = 0x90;
        break;
    }
    indexRequest = UiWindow_CreateChoiceRequest((u32)&requestStorage);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)indexRequest);
    return indexRequest;
}
