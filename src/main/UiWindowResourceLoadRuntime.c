#include "resource_load_descriptor.h"
#include "ui_object.h"
#include "sprite_instance.h"
typedef struct {
    u32 messageId;
    u32 parameter;
    u32 w2;
} UiLoadMessage;

typedef struct {
    u8 descriptorCount;
    u8 padding01[3];
    ResourceLoadDescriptor *descriptors;
    u32 receiver;
    u32 payload;
} ResourceLoadStartInfo;

typedef struct {
    u8 type;
    u8 state;
    u8 allocationHeapId;
    u8 unloadTemporaryIconPalette : 1;
    u8 iconStripCreationPending : 1;
    u8 reserved : 6;
    u32 key;
    u32 payload;
    u32 auxiliaryValue;
} ResourceLoadEntry;

typedef struct {
    s32 destroyRequested : 1;
    s32 restoresCommonBanks : 1;
    s32 cleanedUp : 1;
    u32 reserved : 29;
} ResourceLoadLifecycle;

typedef struct {
    u8 padding00[0x78];
    u32 objectFlags;
    u32 completionReceiver;
    ResourceLoadLifecycle lifecycle;
    u8 completed;
    u8 entryCount;
    u8 padding86[2];
    u32 completionPayload;
    u32 newLoadKindMask;
    u32 completedWaitKindMask;
    ResourceLoadEntry entries[1];
} ResourceLoadGroupView;

typedef struct { u8 unitReferenceKind; u8 b; u8 c; u8 d; u32 unitReference; } ChoiceFaceLoadParameters;
typedef struct { u32 sourceUnit; u16 initialAnimationId; u8 initialAnimationFlags; u8 initialFacing : 4; u8 positionOverrideMode : 4; } ActorCloneLoadParameters;

u32 gResourceLoadSharedPayloadBuffersStorage[3];

extern u8 gUiWindowNumericLayoutLoadKeyStorage[];
extern u8 gUiWindowNumericLayoutKeyStorage[];

extern void UiResource_FreeLoadedData(u32);
extern void ResourceLoad_RequestDestroy(u32);
extern void UiTexture_Release(u32);
extern void MsgGroup_Unload(u32);
extern void SystemData_FreeTable(u32);
extern void EventScript_ReleaseChoiceFaceTexture(void);
extern void Mem_Free(u32);
extern void SndPlayer_UnloadArchive(u32);
extern void Sound_UnloadCommonBanks(u32);
extern void ItemIcon_UnloadSlot(u32);
extern void UnitActor_ReleaseAndRemoveUnit(u32);
extern void ResourceLoad_ReleaseEntryDataPair(void);
extern s32 UiTexture_FindByName(u32);
extern s32 UiResource_GetTextureNameCount(u32);
extern s32 UiTexture_IsLoadRequestInactive(u32);
extern void *UiResourceBatch_Reserve(void *);
extern u32 UiResourceBatch_RequestDsl(void *, u32, s32);
extern u32 UiResourceBatch_RequestTexture(void *, u32, s32);
extern void UiResourceBatch_EndSubmission(void *);
extern void MI_CpuFill8(void *, s32, s32);
extern s32 MsgGroup_GetLoadState(u32);
extern void Msg_LoadGroup(u32, u32, s32);
#include "save_data.h"
extern void SystemData_LoadTable(u32, s32);
extern u32 Unit_ResolveSelector(u32);
extern u32 Unit_GetFaceTextureId(u32);
extern void EventScript_EnsureChoiceFaceTexture(u32, u32);
extern u32 Language_GetResourceIndex(void);
extern u32 Language_GetResourceCode(void);
extern void OS_SPrintf(void *, u32, u32);
extern u32 FileEntry_Open(void *);
extern s32 FileEntry_GetSize(u32);
extern u32 Mem_AllocFromHeap(u32, s32, s32, s32);
extern void FileEntry_StartRead(u32, u32, s32);
extern u32 FileEntry_OpenPacked(u32, void *, u32, s32);
extern u32 EventAudio_LoadMidi(u32);
extern s32 Sound_HasCommonBank(u32);
extern void Sound_RequestCommonBanks(u32);
extern void ItemIcon_StartBankLoad(u32, u32);
extern s32 ItemIcon_GetPaletteData();
extern void ItemIcon_StartPaletteLoad(u32);
extern u32 Battle_CloneUnitWithActor(u32, u32, u32, u32);
extern SpriteInstance *UnitActor_GetRenderInstanceByUnit(u32);
extern void UnitActor_SetPositionCallbackByUnit(u32, void *);
extern s32 ResourceLoad_GetEntryDataHeader(void);
extern void ResourceLoad_BeginEntryDataPairLoads(u32, u32);
extern s32 UiResource_CopyTextureNamePointers(u32, void *, s32);
extern u32 ResourceLoad_StartReferencedTextures(u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern u32 gResourceLoadBufferLoadingMask[];
extern u32 gResourceLoadLocalizedTextPathFormats[];
extern u8 gHelpWindowObjectId[];
extern void UiObj_CallHandler(u32 object, UiLoadMessage *message);
extern u32 UiObj_Create(u32 objectStorage, u32 size, void *handlerAddress, UiLoadMessage *initMessage);
extern s32 strcmp(u32 a, u32 b);
extern void UiObj_RequestDestroy(void *);
extern void UiWindow_RegisterNumericWindow(s32, void *);
extern void MI_CpuCopy8(void *, void *, s32);
extern void *ResourceLoad_GetFilePayloadByKey(void *, void *);
extern void *UiElements_BuildFromLayout(void *, void *, s32, void *);
extern void UiElement_SetVisibleWithChildren(void *, u32);
extern void UiWindow_RefreshDisplayedNumericValue(void *);
extern void UiObj_ConfigureTransitions(void *, void *);
extern void LineStepper_StepYMajor(void *);
extern u8 *SaveData_GetUnitRosterBase(void);
extern void SaveData_AdjustBoundedIntCounter(s32);
extern void SaveData_AdjustChargeAmountClamped(s32);
extern void UiWindow_PlayNumericAdjustmentSound(void *);
extern s32 Stub_ReturnZero(void *, s32);
extern u32 UiWindow_ReadNumericWindowSourceValue(u8 *);
extern void LineStepper_InitYMajor(void *, u32, u32, u32, u32);
extern u8 **UiElement_FindById(void *, u32);
extern void UiImage_SetColorIndices(void *, u32, u32, u32);
extern s32 Battle_GetContext(void);
extern s32 UnitActor_AreAllQueuesEmpty(void *);
extern s32 SystemData_PollLoads(void);
extern s32 Sound_FinishCommonBankLoads(u32);
extern s32 ItemIcon_PollLoads(void);
extern s32 ResourceLoad_PollEntryDataPairLoads(void);
extern s32 UiResource_AreLoadsComplete(void);
extern s32 FileEntry_IsDone(u32);
extern void FileEntry_Close(u32);
extern s32 SndPlayer_FinishArchiveLoad(u32);
extern u32 ItemIcon_CreateTextureStrip(void *, u32, s32);
extern u8 gItemIconTextureNameStorage[];

typedef struct { s32 closeRequested : 1; u32 reserved : 31; } NumericWindowCloseFlags;
typedef struct { u32 words[2]; } ResourceLoadDescriptorWords;
typedef struct { u16 values[8]; } UiTransitionPreset;

typedef struct {
    u8 pad0[0x78]; u32 objectFlags; u32 displayType; s32 lifecyclePhase; s32 valueSourceMode; u32 localValue; s32 placementMode; s16 xPlacementOperand; s16 yPlacementOperand;
    u32 animatedValue; u8 pad1[0x24]; s32 remainingAnimationSteps; u32 displayedValue; NumericWindowCloseFlags closeFlags; void *resourceLoadRequest;
} UiNumericWindowStateView;

/* mwccarm sorts each batch of const objects by size, and a batch ends at the next
 * function, so each table is defined before its first user to keep the .rodata order. */
const ResourceLoadDescriptor gUiWindowNumericLayoutLoadDescriptor = {0, 0xff, {0, 0}, (u32)gUiWindowNumericLayoutLoadKeyStorage};
const u32 gUiWindowNumericVariantElementIds[4] = {0, 5, 10, 0x18};
const u16 gUiWindowNumericTransitionPreset[8] = {4, 0x80, 0, 0, 4, 0x80, 0, 0};

s32 UiWindow_HandleNumericWindowMessage(UiNumericWindowStateView *window, u32 *message) {
    switch (message[0]) {
    case 1: {
        ResourceLoadDescriptorWords loadDescriptor = *(ResourceLoadDescriptorWords *)&gUiWindowNumericLayoutLoadDescriptor;
        *(u32 *)&window->closeFlags = 0;
        {
            u32 displayType = message[1];
            window->displayType = displayType;
            UiWindow_RegisterNumericWindow(displayType, window);
        }
        if (message[2] != 0) MI_CpuCopy8((void *)message[2], (u8 *)window + 0x84, 0x10);
        else MI_CpuFill8((u8 *)window + 0x84, 0, 0x10);
        if (window->displayType == 4 && window->valueSourceMode == 0) window->valueSourceMode = 2;
        window->lifecyclePhase = 1;
        MI_CpuFill8((u8 *)window + 0x94, 0, 0x2c);
        window->resourceLoadRequest = (void *)ResourceLoad_Start((u32)&loadDescriptor, 1, (u32)window);
        break;
    }
    case 7: {
        void *layoutData;
        u8 *layoutRect;
        s32 selectedVariantIndex, variantIndex;
        s16 windowX, windowY, windowWidth, windowHeight;
        UiTransitionPreset transitionPreset;
        layoutData = ResourceLoad_GetFilePayloadByKey(window->resourceLoadRequest, gUiWindowNumericLayoutKeyStorage);
        if (window == 0) layoutRect = 0;
        else layoutRect = UiElements_BuildFromLayout(&((UiObj *)window)->elementStorage, layoutData, 6, window);
        switch (window->displayType) {
        case 1: selectedVariantIndex = 0; break;
        case 0: case 2: selectedVariantIndex = 1; break;
        case 3: selectedVariantIndex = 2; break;
        case 4: selectedVariantIndex = 3; break;
        default: break;
        }
        variantIndex = 0;
        goto c7;
    b7:
        {
            void *variantElement = UiElement_FindById(&((UiObj *)window)->elementStorage, gUiWindowNumericVariantElementIds[variantIndex]);
            UiElement_SetVisibleWithChildren(variantElement, (u8)(variantIndex == selectedVariantIndex ? 1 : 0));
        }
        variantIndex++;
    c7:
        if ((u32)variantIndex < 4) goto b7;
        UiWindow_RefreshDisplayedNumericValue(window);
        {
            s32 placementMode = window->placementMode;
            windowX = *(s16 *)(layoutRect + 4);
            windowY = *(s16 *)(layoutRect + 6);
            windowWidth = *(s16 *)(layoutRect + 8);
            windowHeight = *(s16 *)(layoutRect + 10);
            switch (placementMode) {
            case 1: case 2:
                if (window->xPlacementOperand > 0x800) window->xPlacementOperand = windowX + (window->xPlacementOperand - 0xfff);
                if (window->yPlacementOperand > 0x800) window->yPlacementOperand = windowY + (window->yPlacementOperand - 0xfff);
                windowX = window->xPlacementOperand;
                windowY = window->yPlacementOperand;
                if (window->placementMode == 2) windowY = windowY - windowHeight;
                break;
            case 3:
                if (window->xPlacementOperand > 0x800) window->xPlacementOperand = window->xPlacementOperand - 0xfff;
                if (window->yPlacementOperand > 0x800) window->yPlacementOperand = window->yPlacementOperand - 0xfff;
                windowX = windowX + window->xPlacementOperand;
                windowY = windowY + window->yPlacementOperand;
                break;
            case 0:
            default:
                break;
            }
        }
        UiObj_SetRect(window, windowX, windowY, (u16)windowWidth, (u16)windowHeight);
        transitionPreset = *(UiTransitionPreset *)gUiWindowNumericTransitionPreset;
        if (window->displayType == 4) {
            transitionPreset.values[1] = 0x40;
            transitionPreset.values[5] = 0x40;
        }
        UiObj_ConfigureTransitions(window, &transitionPreset);
        window->lifecyclePhase = 3;
        UiObj_ShowTree(window);
        break;
    }
    case 5:
        window->lifecyclePhase = 4;
        break;
    case 8:
        if (window->lifecyclePhase == 4) {
            u32 currentSourceValue;
            if (window->remainingAnimationSteps > 0) {
                LineStepper_StepYMajor((u8 *)window + 0x94);
                switch (window->valueSourceMode) {
                case 0:
                    {
                        u32 integerCounterValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil;
                        SaveData_AdjustBoundedIntCounter(window->animatedValue - integerCounterValue);
                    }
                    break;
                case 2:
                    {
                        u32 chargeAmountValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->chargeAmount;
                        SaveData_AdjustChargeAmountClamped(window->animatedValue - chargeAmountValue);
                    }
                    break;
                default:
                    window->localValue = window->animatedValue;
                    break;
                }
                UiWindow_RefreshDisplayedNumericValue(window);
                if (window->remainingAnimationSteps <= 0) UiWindow_PlayNumericAdjustmentSound(window);
            } else {
                switch (window->valueSourceMode) {
                case 0: currentSourceValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->gil; break;
                case 2: currentSourceValue = SAVE_MAIN_BLOCK_FROM_ROSTER(SaveData_GetUnitRosterBase())->chargeAmount; break;
                default: currentSourceValue = window->localValue; break;
                }
                if (window->displayedValue != currentSourceValue) UiWindow_RefreshDisplayedNumericValue(window);
                if (window->closeFlags.closeRequested) {
                    UiObj_RequestDestroy(window);
                    window->lifecyclePhase = 5;
                    if (window != 0) window->objectFlags |= 0x80;
                    window->closeFlags.closeRequested = 0;
                }
            }
        }
        break;
    case 2:
        if (window->resourceLoadRequest) {
            ResourceLoad_RequestDestroy((u32)window->resourceLoadRequest);
            window->resourceLoadRequest = 0;
        }
        UiWindow_RegisterNumericWindow(window->displayType, 0);
        break;
    default:
        return Stub_ReturnZero(window, 0);
    }
    return 0;
}

void UiWindow_RequestNumericWindowClose(u8 *window) {
    if (window == 0) return;
    *(u32 *)(window + 0xc4) &= ~1;
    *(u32 *)(window + 0xc4) |= 1;
}

void UiWindow_AdjustAnimatedNumber(u8 *window, s32 delta, s32 suppressSound) {
    s32 atLimit = 0;
    u32 currentValue, maxValue, targetValue;
    if (window == 0) return;
    if (*(s32 *)(window + 0xbc) > 0) currentValue = *(u32 *)(window + 0x9c);
    else currentValue = UiWindow_ReadNumericWindowSourceValue(window);
    maxValue = (*(s32 *)(window + 0x84) == 2) ? 9999 : 99999999;
    if (currentValue >= maxValue && delta > 0) atLimit = 1;
    else if (currentValue == 0 && delta < 0) atLimit = 1;
    if (atLimit) {
        if (suppressSound == 0) UiWindow_PlayNumericAdjustmentSound(window);
        return;
    }
    targetValue = currentValue + delta;
    if (targetValue > maxValue) targetValue = maxValue;
    else if ((s32)targetValue < 0) targetValue = 0;
    delta = targetValue - currentValue;
    if (delta < 0) delta = -delta;
    if (delta >= 20) delta = 20;
    LineStepper_InitYMajor(window + 0x94, currentValue, 0, targetValue, delta);
}

const u16 gUiWindowNumericImageColorElementIds[8] = {0x10, 0x11, 0x12, 0x13, 0x14, 0x15, 0x16, 0x17};

#pragma opt_lifetimes off
void UiWindow_ApplyNumericWindowImageColors(u8 *window, s32 firstColorIndex, s32 secondColorIndex, u32 cornerColorMode) {
    u32 secondIndexByte, firstIndexByte, i;
    firstIndexByte = firstColorIndex;
    secondIndexByte = secondColorIndex;
    i = 0;
    firstIndexByte &= 0xff;
    secondIndexByte &= 0xff;
    goto cond;
body:
    {
        u8 **imageElement = UiElement_FindById(&((UiObj *)window)->elementStorage, gUiWindowNumericImageColorElementIds[i]);
        u8 *imageData = *imageElement;
        u32 firstIndex, secondIndex;
        if (firstColorIndex == -1) firstIndex = imageData[0x10]; else firstIndex = firstIndexByte;
        if (secondColorIndex == -1) secondIndex = imageData[0x11]; else secondIndex = secondIndexByte;
        UiImage_SetColorIndices(imageElement, firstIndex, secondIndex, cornerColorMode);
        i++;
    }
cond:
    if (i < 8) goto body;
}
#pragma opt_lifetimes reset

s32 ResourceLoad_SkipActorPositionUpdateCallback(void) { return -1; }

const UiLoadMessage gResourceLoadReadyMessageTemplate = {7, 0, 0};

#pragma opt_lifetimes off
#pragma opt_strength_reduction off
#pragma opt_propagation off
void ResourceLoad_Poll(ResourceLoadGroupView *group) {
    UiLoadMessage message = *(UiLoadMessage *)&gResourceLoadReadyMessageTemplate;
    ResourceLoadEntry *entries;
    ResourceLoadEntry *entry;
    ResourceLoadEntry *scanEntries;
    s32 i;
    if (group->completed == 1) {
        if (group->lifecycle.destroyRequested == 0) return;
        UiObj_RequestDestroy(group);
        if (group != 0) group->objectFlags |= 0x80;
        group->lifecycle.destroyRequested = 0;
        return;
    }
    if (group->newLoadKindMask & 0x1000) {
        s32 actorQueuesIdle;
        if (Battle_GetContext() == 0) actorQueuesIdle = 1;
        else actorQueuesIdle = UnitActor_AreAllQueuesEmpty((u8 *)Battle_GetContext() + 0x1b8 + 0x9c00);
        if (actorQueuesIdle != 0) {
            group->completedWaitKindMask |= 0x1000;
            group->newLoadKindMask &= ~0x1000;
        }
    }
    entries = group->entries;
    i = 0;
    goto cond1;
body1:
    {
        entry = entries + i;
        switch (entry->state) {
        case 1:
            switch (entry->type) {
            case 3:
                if (MsgGroup_GetLoadState(entry->key) == 2) entry->state = 0;
                break;
            case 0: case 1:
                entry->state = 0;
                break;
            case 2:
                if (UiTexture_FindByName(entry->key) == 0) {
                    entry->state = 4;
                } else if (UiTexture_IsLoadRequestInactive(entry->payload) != 0) {
                    entry->state = 0;
                }
                break;
            case 4:
                if (SystemData_PollLoads() != 0) entry->state = 0;
                break;
            case 5:
                entry->state = 0;
                break;
            case 6:
                if ((gResourceLoadBufferLoadingMask[0] & (1 << (u16)entry->key)) == 0) entry->state = 0;
                break;
            case 9:
                if (Sound_FinishCommonBankLoads(entry->key) != 0) entry->state = 0;
                break;
            case 10:
                if (ItemIcon_PollLoads() != 0) entry->state = 0;
                break;
            case 13:
                if (ResourceLoad_PollEntryDataPairLoads() != 0) entry->state = 0;
                break;
            default:
                break;
            }
            break;
        case 2:
            switch (entry->type) {
            case 3:
                if (MsgGroup_GetLoadState(entry->key) == 2) entry->state = 3;
                break;
            case 4:
                if (SystemData_PollLoads() != 0) entry->state = 3;
                break;
            case 5:
                if (UiResource_AreLoadsComplete() != 0) entry->state = 3;
                break;
            case 6:
                if (FileEntry_IsDone(entry->auxiliaryValue) != 0) {
                    u32 sharedPayloadIndex = (u16)entry->key;
                    FileEntry_Close(entry->auxiliaryValue);
                    entry->auxiliaryValue = 0;
                    entry->state = 3;
                    if (sharedPayloadIndex < 3) gResourceLoadBufferLoadingMask[0] &= ~(1 << sharedPayloadIndex);
                }
                break;
            case 7:
                if (FileEntry_IsDone(entry->auxiliaryValue) != 0) {
                    FileEntry_Close(entry->auxiliaryValue);
                    entry->auxiliaryValue = 0;
                    entry->state = 3;
                }
                break;
            case 8:
                if (SndPlayer_FinishArchiveLoad(entry->payload) != 0) entry->state = 3;
                break;
            case 9:
                if (Sound_FinishCommonBankLoads(entry->key) != 0) entry->state = 3;
                break;
            case 10:
                if (ItemIcon_PollLoads() != 0) entry->state = 3;
                break;
            case 11:
                if (entry->iconStripCreationPending) {
                    if (ItemIcon_PollLoads() != 0) {
                        entry->payload = ItemIcon_CreateTextureStrip(gItemIconTextureNameStorage, (u16)entry->key, 3);
                        entry->iconStripCreationPending = 0;
                    }
                } else if (UiTexture_IsLoadRequestInactive(entry->payload) != 0) {
                    if (entry->unloadTemporaryIconPalette) ItemIcon_UnloadSlot(3);
                    entry->state = 3;
                }
                break;
            case 12:
                if (group->completedWaitKindMask & 0x1000) entry->state = 3;
                break;
            case 13:
                if (ResourceLoad_PollEntryDataPairLoads() != 0) entry->state = 3;
                break;
            default:
                break;
            }
            break;
        case 0: case 3: case 4:
        default:
            break;
        }
    }
    i++;
cond1:
    if (i < group->entryCount) goto body1;
    i = 0;
    goto cond2;
body2:
    {
        u8 entryState;
        scanEntries = group->entries;
        entryState = scanEntries[i].state;
        if (entryState != 0 && entryState != 3 && entryState != 4) goto out2;
        i++;
    }
cond2:
    if (i < group->entryCount) goto body2;
out2:
    if (i < group->entryCount) return;
    message.parameter = group->completionPayload;
    UiObj_CallHandler(group->completionReceiver, &message);
    group->completed = 1;
}
#pragma opt_propagation reset
#pragma opt_strength_reduction reset
#pragma opt_lifetimes reset

#pragma opt_strength_reduction off
void ResourceLoad_Cleanup(ResourceLoadGroupView *group) {
    ResourceLoadEntry *entry;
    s32 entryIndex;
    if (group == 0) return;
    if (group->lifecycle.cleanedUp) return;
    if (group->lifecycle.restoresCommonBanks) return;
    entryIndex = 0;
    goto cond;
body:
    {
        entry = group->entries + entryIndex;
        if (entry->state != 3) {
            entry->payload = 0;
            goto next;
        }
        switch (entry->type) {
        case 0:
            UiResource_FreeLoadedData(entry->payload);
            break;
        case 1:
            UiResource_FreeLoadedData(entry->payload);
            if (entry->auxiliaryValue != 0) {
                ResourceLoad_RequestDestroy(entry->auxiliaryValue);
                entry->auxiliaryValue = 0;
            }
            break;
        case 2:
            UiTexture_Release(entry->payload);
            break;
        case 3:
            MsgGroup_Unload(entry->key);
            break;
        case 4:
            SystemData_FreeTable(entry->key);
            break;
        case 5:
            EventScript_ReleaseChoiceFaceTexture();
            break;
        case 6: {
            u32 sharedPayloadIndex = (u16)entry->key;
            if (sharedPayloadIndex < 3) {
                Mem_Free(gResourceLoadSharedPayloadBuffersStorage[sharedPayloadIndex]);
                gResourceLoadSharedPayloadBuffersStorage[sharedPayloadIndex] = 0;
            } else {
                Mem_Free(entry->payload);
            }
            break;
        }
        case 7:
            Mem_Free(entry->payload);
            break;
        case 8:
            SndPlayer_UnloadArchive(entry->payload);
            break;
        case 9:
            Sound_UnloadCommonBanks(entry->key);
            break;
        case 10: {
            u32 packedIconLoadArgument = entry->key;
            u32 iconBankIndex = (u16)(packedIconLoadArgument >> 16);
            u32 iconLoadKind = (u16)packedIconLoadArgument;
            switch (iconLoadKind) {
            case 0: ItemIcon_UnloadSlot(iconBankIndex); break;
            case 1: ItemIcon_UnloadSlot(3); break;
            }
            break;
        }
        case 11:
            UiTexture_Release(entry->payload);
            break;
        case 12:
            UnitActor_ReleaseAndRemoveUnit(entry->payload);
            break;
        case 13:
            ResourceLoad_ReleaseEntryDataPair();
            break;
        default:
            break;
        }
        entry->payload = 0;
    }
next:
    entryIndex++;
cond:
    if (entryIndex < group->entryCount) goto body;
    group->lifecycle.cleanedUp = 1;
}
#pragma opt_strength_reduction reset

const u32 gResourceLoadCommonBankReplacementIds[3] = {2, 4, 8};

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
s32 ResourceLoad_HandleMessage(ResourceLoadGroupView *groupObject, u32 *messageWords) {
    ResourceLoadGroupView *group = groupObject;
    u32 *message = messageWords;
    switch (message[0]) {
    case 1: {
        ResourceLoadStartInfo *startInfo = (ResourceLoadStartInfo *)message[1];
        s32 descriptorIndex;
        s32 uiBatchNeeded;
        s32 iconStripRequestSeen = 0;
        void *batch;
        u8 xbuf[0x40];
        u8 localizedPayloadPath[0x40];
        ResourceLoadDescriptor *descriptor;
        u8 localizedPackedArchivePath[0x40];
        u8 localizedResourcePath[0x40];
        u32 textureNames[20];
        group->completed = iconStripRequestSeen;
        group->completionReceiver = startInfo->receiver;
        uiBatchNeeded = iconStripRequestSeen;
        group->completionPayload = startInfo->payload;
        *(u32 *)((u8 *)group + 0x80) = iconStripRequestSeen;
        group->newLoadKindMask = iconStripRequestSeen;
        descriptorIndex = iconStripRequestSeen;
        group->completedWaitKindMask = iconStripRequestSeen;
        descriptor = startInfo->descriptors;
        goto cond1;
    body1:
        switch (descriptor->type) {
        case 0: case 1:
            goto found;
        case 2:
            switch (UiTexture_FindByName(descriptor->value)) { case 0: goto found; }
            goto next1;
        case 15:
            if (UiResource_GetTextureNameCount(descriptor->value) != 0) {
            found:
                uiBatchNeeded = 1;
                goto after1;
            }
            break;
        default:
            break;
        }
    next1:
        descriptorIndex++;
        descriptor++;
    cond1:
        if (descriptorIndex < startInfo->descriptorCount) goto body1;
    after1:
        if (uiBatchNeeded != 0) batch = UiResourceBatch_Reserve(group);
        descriptor = startInfo->descriptors;
        descriptorIndex = 0;
        group->entryCount = 0;
        goto cond2;
    body2:
        {
            ResourceLoadEntry *entries;
            ResourceLoadEntry *currentEntry;
            s32 x8;
            s32 x9;
            u32 n;
            entries = group->entries;
            n = group->entryCount;
            currentEntry = entries + n;
            MI_CpuFill8(currentEntry, 0, 0x10);
            entries[n].type = descriptor->type;
            currentEntry->allocationHeapId = descriptor->allocationHeapId;
            currentEntry->key = descriptor->value;
            switch (descriptor->type) {
            case 0: case 1:
                currentEntry->payload = UiResourceBatch_RequestDsl(batch, descriptor->value, 2);
                currentEntry->state = 2;
                group->entryCount++;
                break;
            case 2:
                currentEntry->payload = UiTexture_FindByName(descriptor->value);
                if (currentEntry->payload != 0) {
                    if (UiTexture_IsLoadRequestInactive(currentEntry->payload) != 0) currentEntry->state = 0;
                    else currentEntry->state = 1;
                } else {
                    currentEntry->payload = UiResourceBatch_RequestTexture(batch, descriptor->value, 3);
                    currentEntry->state = 2;
                }
                group->entryCount++;
                break;
            case 3: {
                s32 messageGroupLoadState = MsgGroup_GetLoadState(descriptor->value);
                switch (messageGroupLoadState) {
                case 0: {
                    n = descriptor->allocationHeapId;
                    if (n == 0xff) n = 8;
                    Msg_LoadGroup(n, descriptor->value, 1);
                    currentEntry->state = 2;
                    break;
                }
                case 1:
                    currentEntry->state = 1;
                    break;
                case 2:
                    currentEntry->state = 0;
                    break;
                }
                currentEntry->payload = 0;
                group->entryCount++;
                break;
            }
            case 4: {
                u8 tableEntryLoadState;
                if (SystemData_GetTable(descriptor->value) != 0) {
                    tableEntryLoadState = 1;
                } else {
                    SystemData_LoadTable(descriptor->value, -1);
                    tableEntryLoadState = 2;
                }
                currentEntry->state = tableEntryLoadState;
                currentEntry->payload = 0;
                group->entryCount++;
                break;
            }
            case 5: {
                ChoiceFaceLoadParameters *faceLoadParameters = (ChoiceFaceLoadParameters *)descriptor->value;
                u32 faceTextureFlagValue;
                switch (faceLoadParameters->unitReferenceKind) {
                case 0:
                    faceTextureFlagValue = faceLoadParameters->b != 0 ? 1 : 0;
                    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(Unit_ResolveSelector(faceLoadParameters->unitReference & 0xff)), faceTextureFlagValue);
                    break;
                case 1:
                    faceTextureFlagValue = faceLoadParameters->b != 0 ? 1 : 0;
                    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(faceLoadParameters->unitReference), faceTextureFlagValue);
                    break;
                }
                currentEntry->payload = 0;
                currentEntry->state = 2;
                group->entryCount++;
                break;
            }
            case 6: {
                x8 = (u16)descriptor->value;
                if ((u32)x8 < 3) {
                    if (gResourceLoadSharedPayloadBuffersStorage[x8] == 0) {
                        OS_SPrintf(localizedPayloadPath, *(u32 *)(gHelpWindowObjectId + 4 + x8 * 4), Language_GetResourceIndex());
                        currentEntry->auxiliaryValue = FileEntry_Open(localizedPayloadPath);
                        x9 = FileEntry_GetSize(currentEntry->auxiliaryValue);
                        n = descriptor->allocationHeapId;
                        if (n == 0xff) n = 6;
                        gResourceLoadSharedPayloadBuffersStorage[x8] = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                        FileEntry_StartRead(currentEntry->auxiliaryValue, gResourceLoadSharedPayloadBuffersStorage[x8], x9);
                        gResourceLoadBufferLoadingMask[0] |= 1 << x8;
                        currentEntry->state = 2;
                    } else {
                        if (gResourceLoadBufferLoadingMask[0] & (1 << x8)) currentEntry->state = 1;
                        else currentEntry->state = 0;
                    }
                } else {
                    u32 packedIndexData;
                    u8 *packedArchivePath;
                    x9 = (u16)(descriptor->value >> 16);
                    packedIndexData = 0;
                    switch (x8) {
                    case 3:
                        packedIndexData = gResourceLoadBufferLoadingMask[3];
                        OS_SPrintf(localizedPackedArchivePath, gResourceLoadLocalizedTextPathFormats[3], Language_GetResourceIndex());
                        packedArchivePath = localizedPackedArchivePath;
                        break;
                    case 4:
                        packedIndexData = gResourceLoadBufferLoadingMask[4];
                        OS_SPrintf(localizedPackedArchivePath, gResourceLoadLocalizedTextPathFormats[4], Language_GetResourceIndex());
                        packedArchivePath = localizedPackedArchivePath;
                        break;
                    case 5:
                        packedIndexData = gResourceLoadBufferLoadingMask[5];
                        OS_SPrintf(localizedPackedArchivePath, gResourceLoadLocalizedTextPathFormats[5], Language_GetResourceIndex());
                        packedArchivePath = localizedPackedArchivePath;
                        break;
                    }
                    currentEntry->auxiliaryValue = FileEntry_OpenPacked(packedIndexData, packedArchivePath, x9, 1);
                    x9 = FileEntry_GetSize(currentEntry->auxiliaryValue);
                    n = descriptor->allocationHeapId;
                    if (n == 0xff) n = 6;
                    currentEntry->payload = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                    FileEntry_StartRead(currentEntry->auxiliaryValue, currentEntry->payload, x9);
                    currentEntry->state = 2;
                }
                group->entryCount++;
                break;
            }
            case 7: {
                u32 localizedPathFormat = currentEntry->key;
                OS_SPrintf(localizedResourcePath, localizedPathFormat, Language_GetResourceCode());
                currentEntry->auxiliaryValue = FileEntry_Open(localizedResourcePath);
                x8 = FileEntry_GetSize(currentEntry->auxiliaryValue);
                n = descriptor->allocationHeapId;
                if (n == 0xff) n = 5;
                currentEntry->payload = Mem_AllocFromHeap(n, x8 >= 0 ? x8 : -x8, 5, 1);
                FileEntry_StartRead(currentEntry->auxiliaryValue, currentEntry->payload, x8);
                currentEntry->state = 2;
                group->entryCount++;
                break;
            }
            case 8:
                currentEntry->payload = EventAudio_LoadMidi(currentEntry->key);
                currentEntry->state = 2;
                group->entryCount++;
                break;
            case 9: {
                if (Sound_HasCommonBank(currentEntry->key) != 0) {
                    currentEntry->state = 1;
                } else {
                    x9 = 0;
                    goto c9a;
                b9a:
                    if (currentEntry->key == gResourceLoadCommonBankReplacementIds[x9]) goto d9a;
                    x9++;
                c9a:
                    if ((u32)x9 < 3) goto b9a;
                d9a:
                    if ((u32)x9 < 3) {
                        x9 = 0;
                        goto c9b;
                    b9b:
                        {
                            n = gResourceLoadCommonBankReplacementIds[x9];
                            if (Sound_HasCommonBank(n) != 0) {
                                currentEntry->auxiliaryValue = n;
                                Sound_UnloadCommonBanks(n);
                                goto d9b;
                            }
                        }
                        x9++;
                    c9b:
                        if ((u32)x9 < 3) goto b9b;
                    }
                d9b:
                    Sound_RequestCommonBanks(currentEntry->key);
                    currentEntry->state = 2;
                }
                currentEntry->payload = 0;
                group->entryCount++;
                break;
            }
            case 10: {
                u32 packedIconLoadArgument = currentEntry->key;
                u32 iconLoadHeapId = descriptor->allocationHeapId;
                u32 iconLoadKind = (u16)packedIconLoadArgument;
                u32 iconBankIndex = (u16)(packedIconLoadArgument >> 16);
                if (iconLoadHeapId == 0xff) iconLoadHeapId = 5;
                switch (iconLoadKind) {
                case 0:
                    ItemIcon_StartBankLoad(iconBankIndex, iconLoadHeapId);
                    currentEntry->state = 2;
                    break;
                case 1:
                    if (ItemIcon_GetPaletteData(iconBankIndex) != 0) {
                        currentEntry->state = 1;
                    } else {
                        ItemIcon_StartPaletteLoad(iconLoadHeapId);
                        currentEntry->state = 2;
                    }
                    break;
                }
                group->entryCount++;
                break;
            }
            case 11:
                if (iconStripRequestSeen != 0 || currentEntry->key == 0) {
                    currentEntry->type = 0x10;
                    currentEntry->state = 0;
                } else {
                    currentEntry->unloadTemporaryIconPalette = 0;
                    if (ItemIcon_GetPaletteData() == 0) {
                        ItemIcon_StartPaletteLoad(5);
                        currentEntry->unloadTemporaryIconPalette = 1;
                    }
                    iconStripRequestSeen = 1;
                    currentEntry->iconStripCreationPending = 1;
                    currentEntry->state = 2;
                    group->entryCount++;
                }
                break;
            case 12: {
                ActorCloneLoadParameters *cloneLoadParameters = (ActorCloneLoadParameters *)currentEntry->key;
                x8 = cloneLoadParameters->sourceUnit;
                currentEntry->payload = Battle_CloneUnitWithActor(x8, cloneLoadParameters->initialAnimationId, cloneLoadParameters->initialFacing, cloneLoadParameters->initialAnimationFlags);
                if (cloneLoadParameters->positionOverrideMode == 1) {
                    SpriteInstance *cloneRenderInstance = UnitActor_GetRenderInstanceByUnit(currentEntry->payload);
                    cloneRenderInstance->projectedXBits = 0;
                    cloneRenderInstance->projectedYBits = 0;
                    cloneRenderInstance->projectedZBits = 0;
                    UnitActor_SetPositionCallbackByUnit(currentEntry->payload, ResourceLoad_SkipActorPositionUpdateCallback);
                }
                currentEntry->key = x8;
                currentEntry->state = 2;
                group->entryCount++;
                break;
            }
            case 13:
                if (ResourceLoad_GetEntryDataHeader() != 0) {
                    currentEntry->state = 1;
                } else {
                    if (descriptor->allocationHeapId == 0xff) ResourceLoad_BeginEntryDataPairLoads((u16)descriptor->value, 7);
                    else ResourceLoad_BeginEntryDataPairLoads((u16)descriptor->value, descriptor->allocationHeapId);
                    currentEntry->state = 2;
                }
                currentEntry->payload = 0;
                group->entryCount++;
                break;
            case 15: {
                x8 = UiResource_CopyTextureNamePointers(descriptor->value, textureNames, 20);
                x9 = 0;
                goto c15;
            b15:
                {
                    ResourceLoadEntry *textureEntries = group->entries;
                    u32 appendedEntryIndex = group->entryCount;
                    u32 existingTexture;
                    textureEntries[appendedEntryIndex].type = 2;
                    currentEntry = textureEntries + appendedEntryIndex;
                    existingTexture = UiTexture_FindByName(textureNames[x9]);
                    currentEntry->payload = existingTexture;
                    if (existingTexture != 0) {
                        if (UiTexture_IsLoadRequestInactive(existingTexture) != 0) currentEntry->state = 0;
                        else currentEntry->state = 1;
                    } else {
                        currentEntry->payload = UiResourceBatch_RequestTexture(batch, textureNames[x9], 3);
                        currentEntry->state = 2;
                    }
                    group->entryCount++;
                    x9++;
                }
            c15:
                if (x9 < x8) goto b15;
                break;
            }
            case 16:
                currentEntry->state = 0;
                currentEntry->payload = 0;
                group->entryCount++;
                break;
            default:
                break;
            }
            if (currentEntry->type < 14 && currentEntry->state == 2) group->newLoadKindMask |= 1 << currentEntry->type;
            descriptor++;
            descriptorIndex++;
        }
    cond2:
        if (descriptorIndex < startInfo->descriptorCount) goto body2;
        if (uiBatchNeeded != 0) UiResourceBatch_EndSubmission(batch);
        UiObj_SetRect(group, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(group);
        ResourceLoad_Poll(group);
        break;
    }
    case 7: {
        ResourceLoadEntry *completionEntry;
        s32 completionEntryIndex;
        completionEntryIndex = 0;
        goto c7;
    b7:
        {
            completionEntry = group->entries + completionEntryIndex;
            if (completionEntry->state == 2) {
                switch (completionEntry->type) {
                case 0: case 2:
                    completionEntry->state = 3;
                    break;
                case 1: {
                    u32 completedResourceData = message[1];
                    if (completedResourceData == 0) {
                        completionEntry->auxiliaryValue = ResourceLoad_StartReferencedTextures(completionEntry->payload, group);
                        if (completionEntry->auxiliaryValue == 0) completionEntry->state = 3;
                    } else if (completionEntry->auxiliaryValue != 0) {
                        if (completionEntry->payload == completedResourceData) completionEntry->state = 3;
                    }
                    break;
                }
                }
            }
            completionEntryIndex++;
        }
    c7:
        if (completionEntryIndex < group->entryCount) goto b7;
        ResourceLoad_Poll(group);
        break;
    }
    case 8:
        ResourceLoad_Poll(group);
        break;
    case 2:
        ResourceLoad_Cleanup(group);
        break;
    default:
        break;
    }
    return 0;
}
#pragma opt_common_subs reset
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

const UiLoadMessage gResourceLoadStartMessageTemplate = {7, 0, 0};

#pragma opt_lifetimes off
#pragma opt_propagation off
u32 ResourceLoad_StartWithPayload(ResourceLoadDescriptor *descriptors, s32 descriptorCount, u32 receiver, u32 payload)
{
    u32 textureNames[20];
    ResourceLoadStartInfo startInfo;
    UiLoadMessage message;
    s32 needsLoading;
    s32 descriptorIndex;
    s32 textureIndex;
    u8 expandedEntryCount;
    s32 textureCount;
    s32 existingTexture;
    message = gResourceLoadStartMessageTemplate;
    message.parameter = payload;
    if (descriptors == 0 || descriptorCount == 0) {
        if (receiver != 0) UiObj_CallHandler(receiver, &message);
        return 0;
    }
    descriptorIndex = expandedEntryCount = 0;
    goto c1;
b1:
    switch (descriptors[descriptorIndex].type) { case 0xf: expandedEntryCount = expandedEntryCount + UiResource_GetTextureNameCount(descriptors[descriptorIndex].value); break; default: expandedEntryCount = expandedEntryCount + 1; }
    descriptorIndex++;
c1:
    if (descriptorIndex < descriptorCount) goto b1;
    needsLoading = descriptorIndex = 0;
    goto c2;
b2:
    switch (descriptors[descriptorIndex].type) {
    case 2:
        existingTexture = UiTexture_FindByName(descriptors[descriptorIndex].value);
        if (existingTexture == 0) goto fail;
        switch (UiTexture_IsLoadRequestInactive(existingTexture)) { case 0: goto fail; }
        goto next;
    case 3: {
        u32 groupLoadState = MsgGroup_GetLoadState(descriptors[descriptorIndex].value);
        if (groupLoadState == 0 || groupLoadState == 1) goto fail;
        switch (groupLoadState) { case 2: goto next; }
        goto fail;
    }
    case 9:
        switch (Sound_HasCommonBank(descriptors[descriptorIndex].value)) { case 0: goto fail; }
        goto next;
    case 15:
        textureCount = UiResource_CopyTextureNamePointers(descriptors[descriptorIndex].value, textureNames, 0x14);
        textureIndex = 0;
        goto jc;
    jb:
        existingTexture = UiTexture_FindByName(textureNames[textureIndex]);
        if (existingTexture == 0) goto jd;
        if (UiTexture_IsLoadRequestInactive(existingTexture) == 0) goto jd;
        textureIndex++;
    jc:
        if (textureIndex < textureCount) goto jb;
    jd:
        if (textureIndex == textureCount) goto next;
        goto fail;
    case 16:
        goto next;
    case 0: case 1: case 4: case 5: case 6: case 7: case 8: case 10: case 11: case 12: case 13: case 14:
    default:
        goto fail;
    }
fail:
    needsLoading = 1;
    goto done;
next:
    descriptorIndex++;
c2:
    if (descriptorIndex < descriptorCount) goto b2;
done:
    if (needsLoading == 0) {
        if (receiver != 0) UiObj_CallHandler(receiver, &message);
        return 0;
    }
    startInfo.descriptorCount = descriptorCount;
    startInfo.descriptors = descriptors;
    startInfo.receiver = receiver;
    startInfo.payload = payload;
    message.messageId = 1;
    message.parameter = (u32)&startInfo;
    {
        u32 groupHeaderSize = 0x94;
        return UiObj_Create(0, groupHeaderSize + expandedEntryCount * 16, ResourceLoad_HandleMessage, &message);
    }
}
#pragma opt_propagation reset
#pragma opt_lifetimes reset

#pragma opt_strength_reduction off
#pragma opt_lifetimes off
ResourceLoadEntry *ResourceLoad_FindEntryByTypeAndKey(u8 *group, u32 type, u32 key)
{
    ResourceLoadEntry *entries;
    ResourceLoadEntry *entry;
    s32 entryIndex;
    u32 entryType;
    if (group == 0) return 0;
    entryIndex = 0;
    goto cond;
body:
    entries = (ResourceLoadEntry *)(group + 0x94);
    entry = &entries[entryIndex];
    entryType = entries[entryIndex].type;
    if (entryType == type) {
        if (entry->state != 1 && entry->state != 2 && entry->state != 4) {
            switch (entryType) {
            case 0: case 1: case 2:
                if (strcmp(key, entry->key) == 0) return entry;
                break;
            case 6:
                if (key == entry->key) return entry;
                break;
            case 8:
                if (key == entry->key) return entry;
                break;
            case 11:
                return entry;
            case 12:
                if (key == entry->key) return entry;
                break;
            }
        }
    }
    entryIndex++;
cond:
    if (entryIndex < group[0x85]) goto body;
    return 0;
}
#pragma opt_lifetimes reset
#pragma opt_strength_reduction reset

u32 ResourceLoad_GetPayloadByTypeAndKey(u8 *group, u32 type, u32 key)
{
    ResourceLoadEntry *entry;
    if (type == 6) {
        u32 sharedPayloadIndex = (u16)key;
        if (sharedPayloadIndex < 3) return gResourceLoadSharedPayloadBuffersStorage[sharedPayloadIndex];
    }
    entry = ResourceLoad_FindEntryByTypeAndKey(group, type, key);
    if (entry == 0) return 0;
    return entry->payload;
}
