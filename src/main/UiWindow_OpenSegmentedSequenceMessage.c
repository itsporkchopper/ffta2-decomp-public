#include "entry_data.h"
typedef struct {
    u32 sizeMode;
    u32 verticalAnchorMode;
    u32 transitionMode;
    u32 frameStyle;
    u16 xPlacementOperand;
    u16 yPlacementOperand;
    u32 pad14;
    u32 titleSelector;
    u32 revealDelayMode;
    u32 f20;
    u16 messageId;
    u16 pad26;
    void *callbackHost;
    u32 pad2c[2];
} UiSegmentedSequenceMessageParametersView;
typedef struct {
    u8 pad0[0x84];
    u16 menuEntryIndex;
    u8 pad86[10];
    u8 pageCount;
    u8 pageIndex;
    u8 textSequenceKind;
    u8 b93;
    u16 advancePollCount;
    u16 automaticAdvancePollThreshold;
    u16 minimumAdvancePollCount;
    u16 advanceButtonMask;
    u8 pad9c[0x84];
    u32 textRequestAddress;
} UiSegmentedSequenceMessageHostPrefixView;
extern vu16 gTextSubstitutionToken17MessageId;
extern void MI_CpuFill8(void *destination, u32 fillValue, u32 byteCount);
extern void Sound_PlayMenuExtEffect(s32 sequenceId);
extern void *UiWindow_CreateMessageRequest(u32 requestCreationData);
struct UiRequestOpenStatePrefixView;
extern void UiWindow_OpenRequest(struct UiRequestOpenStatePrefixView *request);
void UiWindow_OpenSegmentedSequenceMessage(UiSegmentedSequenceMessageHostPrefixView *sequenceHost)
{
    UiSegmentedSequenceMessageParametersView requestParameters;
    MI_CpuFill8(&requestParameters, 0, 0x34);
    requestParameters.callbackHost = sequenceHost;
    MI_CpuFill8(&requestParameters, 0, 0x24);
    requestParameters.sizeMode = 1;
    requestParameters.verticalAnchorMode = 0;
    requestParameters.frameStyle = 0;
    requestParameters.titleSelector = 0;
    requestParameters.revealDelayMode = 1;
    requestParameters.f20 |= 8;
    requestParameters.transitionMode = 1;
    requestParameters.sizeMode = 1;
    requestParameters.xPlacementOperand = 0x7fff;
    requestParameters.yPlacementOperand = 0x7fff;
    switch (sequenceHost->textSequenceKind) {
    case 4:
        requestParameters.messageId = 0xaff7;
        requestParameters.f20 = (requestParameters.f20 & ~1) | 1;
        Sound_PlayMenuExtEffect(6);
        break;
    case 5:
        requestParameters.messageId = 0xaff6;
        break;
    case 6:
        requestParameters.messageId = SystemData_GetMenuEntryDefinition(sequenceHost->menuEntryIndex)->resultMessageOffset + 0x7c + 0xc000;
        break;
    }
    gTextSubstitutionToken17MessageId = sequenceHost->menuEntryIndex + 0x1770;
    sequenceHost->textRequestAddress = (u32)UiWindow_CreateMessageRequest((u32)&requestParameters);
    UiWindow_OpenRequest((struct UiRequestOpenStatePrefixView *)sequenceHost->textRequestAddress);
    sequenceHost->pageCount = 1;
    sequenceHost->pageIndex = 0;
    sequenceHost->advancePollCount = 0;
    sequenceHost->automaticAdvancePollThreshold = 0;
    sequenceHost->minimumAdvancePollCount = 0x14;
    sequenceHost->advanceButtonMask = 3;
}
