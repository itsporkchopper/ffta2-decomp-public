#pragma opt_propagation off
#pragma opt_common_subs off
#include "resource_load_descriptor.h"
typedef struct { u32 useVariantOneDescriptors : 1; u32 rest : 31; } UiSegmentedSequenceDescriptorVariantBitsView;
typedef struct { s32 useVariantOneDescriptors : 1; s32 rest : 31; } UiSegmentedSequenceInitVariantBitsView;
typedef struct { u16 menuEntryIndex; u16 menuEntryDefinitionIndex; u8 primaryFormatKind; u8 secondaryFormatKind; u8 pad6[2]; UiSegmentedSequenceInitVariantBitsView descriptorVariantFlags; } UiSegmentedSequenceEntryParametersView;
typedef struct { u8 textSequenceKind; u8 pad[3]; u32 unitAddress; UiSegmentedSequenceEntryParametersView *entryParameters; } UiSegmentedSequenceHostInitializationView;
typedef struct { s32 messageId; UiSegmentedSequenceHostInitializationView *initialization; u32 id; } UiSegmentedSequenceHostMessageView;
typedef struct {
    u8 pad0[0x7c];
    u8 lifecyclePhase;
    u8 pad7d[3];
    u32 unitAddress;
    u16 menuEntryIndex;
    u16 menuEntryDefinitionIndex;
    u8 primaryFormatKind;
    u8 secondaryFormatKind;
    u8 pad8a[2];
    UiSegmentedSequenceDescriptorVariantBitsView descriptorVariantFlags;
    u8 pad90[2];
    u8 textSequenceKind;
    u8 pad93[9];
    u32 sequenceControlFlags;
    u8 pada0[0x80];
    u32 textRequestAddress;
    u32 resourceLoadObjectAddress;
} UiSegmentedSequenceHostStateView;
extern const ResourceLoadDescriptor gUiWindowSegmentedSequenceSoundPlayerLoadDescriptor[2];
extern const ResourceLoadDescriptor gUiWindowSegmentedTextLayoutLoadDescriptor;
extern u8 gUiWindowSegmentedTextLayoutKeyStorage[];
extern void UiWindow_OpenSegmentedSequenceMessage(UiSegmentedSequenceHostStateView *sequenceHost);
extern void UiWindow_CreateSegmentedPageRequest(UiSegmentedSequenceHostStateView *pageHost, u32 layoutResourceAddress);
extern u32 ResourceLoad_GetFilePayloadByKey(u32 resourceLoadObjectAddress, void *resourceKey);
extern void UiObj_SetRect(void *object, s32 xPosition, s32 yPosition, u32 width, u32 height);
extern void UiObj_ShowTree(void *object);
extern s32 Stub_ReturnZero(void *o, s32 a);
extern s32 UiWindow_IsRequestReadyToAdvance(u32 requestAddress);
extern s32 UiWindow_PollSegmentedTextAdvance(UiSegmentedSequenceHostStateView *pageHost);
extern s32 UiWindow_AdvanceSegmentedTextPage(UiSegmentedSequenceHostStateView *pageHost);
extern void UiSequence_RequestAdvance(u32 requestAddress);
extern s32 UiWindow_IsRequestComplete(u32 requestAddress);
extern void UiWindow_DestroyRequest(u32 requestAddress);
extern void ResourceLoad_RequestDestroy(u32 resourceLoadObjectAddress);
s32 UiWindow_HandleSegmentedTextSequenceHost(UiSegmentedSequenceHostStateView *sequenceHost, UiSegmentedSequenceHostMessageView *message)
{
    UiSegmentedSequenceHostInitializationView *initialization;
    u32 z;
    u32 sequenceControlFlags;
    switch (message->messageId) {
    case 1:
        z = 0;
        sequenceControlFlags = z & ~4;
        initialization = message->initialization;
        sequenceHost->textSequenceKind = initialization->textSequenceKind;
        sequenceHost->unitAddress = initialization->unitAddress;
        sequenceHost->menuEntryIndex = initialization->entryParameters->menuEntryIndex;
        sequenceHost->menuEntryDefinitionIndex = initialization->entryParameters->menuEntryDefinitionIndex;
        sequenceHost->primaryFormatKind = initialization->entryParameters->primaryFormatKind;
        sequenceHost->secondaryFormatKind = initialization->entryParameters->secondaryFormatKind;
        sequenceHost->descriptorVariantFlags.useVariantOneDescriptors = initialization->entryParameters->descriptorVariantFlags.useVariantOneDescriptors;
        sequenceHost->textRequestAddress = z;
        sequenceHost->sequenceControlFlags = sequenceControlFlags;
        if (sequenceHost->textSequenceKind != 0) { if (sequenceHost->textSequenceKind != 2) { if (sequenceHost->textSequenceKind != 3) goto skip1; } }
        if (sequenceHost->secondaryFormatKind != 4) { if (sequenceHost->secondaryFormatKind != 5) { if (sequenceHost->secondaryFormatKind != 6) goto skip1; } }
        sequenceHost->sequenceControlFlags = (sequenceHost->sequenceControlFlags & ~1) | 1;
    skip1:
        if (sequenceHost->textSequenceKind != 4) { if (sequenceHost->textSequenceKind != 5) { if (sequenceHost->textSequenceKind != 6) sequenceHost->sequenceControlFlags |= 4; } }
        sequenceHost->lifecyclePhase = 1;
        if (((s32)(sequenceHost->sequenceControlFlags << 31) >> 31) != 0) {
            sequenceHost->resourceLoadObjectAddress = ResourceLoad_Start((u32)gUiWindowSegmentedSequenceSoundPlayerLoadDescriptor, 2, (u32)sequenceHost);
        } else if (((s32)(sequenceHost->sequenceControlFlags << 29) >> 31) != 0) {
            sequenceHost->resourceLoadObjectAddress = ResourceLoad_Start((u32)&gUiWindowSegmentedTextLayoutLoadDescriptor, 1, (u32)sequenceHost);
        } else {
            sequenceHost->resourceLoadObjectAddress = ResourceLoad_Start(0, 0, (u32)sequenceHost);
        }
        break;
    case 7:
        if (sequenceHost->textSequenceKind != 4) { if (sequenceHost->textSequenceKind != 5) { if (sequenceHost->textSequenceKind != 6) goto old; } }
        UiWindow_OpenSegmentedSequenceMessage(sequenceHost);
        goto done7;
    old:
        UiWindow_CreateSegmentedPageRequest(sequenceHost, ResourceLoad_GetFilePayloadByKey(sequenceHost->resourceLoadObjectAddress, gUiWindowSegmentedTextLayoutKeyStorage));
    done7:
        UiObj_SetRect(sequenceHost, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(sequenceHost);
        break;
    case 3:
        sequenceHost->lifecyclePhase = 3;
        break;
    case 8:
        switch (sequenceHost->lifecyclePhase) {
        case 3:
            if (UiWindow_IsRequestReadyToAdvance(sequenceHost->textRequestAddress) != 0) sequenceHost->lifecyclePhase = 4;
            break;
        case 4:
            if (UiWindow_PollSegmentedTextAdvance(sequenceHost) != 0) {
                if (UiWindow_AdvanceSegmentedTextPage(sequenceHost) == 0) {
                    UiSequence_RequestAdvance(sequenceHost->textRequestAddress);
                    sequenceHost->lifecyclePhase = 5;
                }
            }
            break;
        case 5:
            if (UiWindow_IsRequestComplete(sequenceHost->textRequestAddress) != 0) {
                UiWindow_DestroyRequest(sequenceHost->textRequestAddress);
                sequenceHost->textRequestAddress = 0;
                sequenceHost->lifecyclePhase = 6;
            }
            break;
        }
        break;
    case 2:
        if (sequenceHost->resourceLoadObjectAddress != 0) {
            ResourceLoad_RequestDestroy(sequenceHost->resourceLoadObjectAddress);
            sequenceHost->resourceLoadObjectAddress = 0;
        }
        break;
    default:
        return Stub_ReturnZero(sequenceHost, 0);
    }
    return 0;
}
