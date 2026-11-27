#include "types.h"
#pragma opt_strength_reduction off
#pragma opt_lifetimes off
#pragma opt_common_subs off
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
extern s32 SystemData_GetTable(u32);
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
extern void Sound_UnloadCommonBanks(u32);
extern void Sound_RequestCommonBanks(u32);
extern void ItemIcon_StartBankLoad(u32, u32);
extern s32 ItemIcon_GetPaletteData();
extern void ItemIcon_StartPaletteLoad(u32);
extern u32 Battle_CloneUnitWithActor(u32, u32, u32, u32);
extern u16 *UnitActor_GetRenderInstanceByUnit(u32);
extern void UnitActor_SetPositionCallbackByUnit(u32, void *);
extern void func_020a3a70(void);
extern s32 ResourceLoad_GetEntryDataHeader(void);
extern void ResourceLoad_BeginEntryDataPairLoads(u32, u32);
extern s32 UiResource_CopyTextureNamePointers(u32, void *, s32);
extern u32 ResourceLoad_StartReferencedTextures(u32, void *);
extern void UiObj_SetRect(void *, s32, s32, u32, u32);
extern void UiObj_ShowTree(void *);
extern void ResourceLoad_Poll(void *);
extern void ResourceLoad_Cleanup(void *);
extern s32 ResourceLoad_SkipActorPositionUpdateCallback(void);
extern u32 gResourceLoadSharedPayloadBuffersStorage[];
extern u32 gResourceLoadBufferLoadingMask[];
extern u32 gResourceLoadLocalizedTextPathFormats[];
extern u8 gHelpWindowObjectId[];
extern u32 gResourceLoadCommonBankReplacementIds[];

typedef struct { u8 type; u8 allocationHeapId; u8 b2; u8 b3; u32 f4; } ResourceLoadDescriptor;
typedef struct { u8 descriptorCount; u8 pad[3]; ResourceLoadDescriptor *descriptors; u32 receiver; u32 payload; } ResourceLoadStartInfo;
typedef struct { u8 type; u8 state; u8 allocationHeapId; u8 unloadTemporaryIconPalette : 1; u8 iconStripCreationPending : 1; u8 g2 : 6; u32 f4; u32 f8; u32 fc; } ResourceLoadEntry;
typedef struct { u8 unitReferenceKind; u8 b; u8 c; u8 d; u32 unitReference; } ChoiceFaceLoadParameters;
typedef struct { u32 sourceUnit; u16 initialAnimationId; u8 initialAnimationFlags; u8 initialFacing : 4; u8 positionOverrideMode : 4; } ActorCloneLoadParameters;
typedef struct {
    u8 pad0[0x7c]; u32 completionReceiver; u32 lifecycleFlags; u8 completed; u8 entryCount; u8 pad86[2]; u32 completionPayload; u32 newLoadKindMask; u32 completedWaitKindMask; ResourceLoadEntry entries[1];
} ResourceLoadGroupView;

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
            switch (UiTexture_FindByName(descriptor->f4)) { case 0: goto found; }
            goto next1;
        case 15:
            if (UiResource_GetTextureNameCount(descriptor->f4) != 0) {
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
            currentEntry->f4 = descriptor->f4;
            switch (descriptor->type) {
            case 0: case 1:
                currentEntry->f8 = UiResourceBatch_RequestDsl(batch, descriptor->f4, 2);
                currentEntry->state = 2;
                group->entryCount++;
                break;
            case 2:
                currentEntry->f8 = UiTexture_FindByName(descriptor->f4);
                if (currentEntry->f8 != 0) {
                    if (UiTexture_IsLoadRequestInactive(currentEntry->f8) != 0) currentEntry->state = 0;
                    else currentEntry->state = 1;
                } else {
                    currentEntry->f8 = UiResourceBatch_RequestTexture(batch, descriptor->f4, 3);
                    currentEntry->state = 2;
                }
                group->entryCount++;
                break;
            case 3: {
                s32 messageGroupLoadState = MsgGroup_GetLoadState(descriptor->f4);
                switch (messageGroupLoadState) {
                case 0: {
                    n = descriptor->allocationHeapId;
                    if (n == 0xff) n = 8;
                    Msg_LoadGroup(n, descriptor->f4, 1);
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
                currentEntry->f8 = 0;
                group->entryCount++;
                break;
            }
            case 4: {
                u8 tableEntryLoadState;
                if (SystemData_GetTable(descriptor->f4) != 0) {
                    tableEntryLoadState = 1;
                } else {
                    SystemData_LoadTable(descriptor->f4, -1);
                    tableEntryLoadState = 2;
                }
                currentEntry->state = tableEntryLoadState;
                currentEntry->f8 = 0;
                group->entryCount++;
                break;
            }
            case 5: {
                ChoiceFaceLoadParameters *faceLoadParameters = (ChoiceFaceLoadParameters *)descriptor->f4;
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
                currentEntry->f8 = 0;
                currentEntry->state = 2;
                group->entryCount++;
                break;
            }
            case 6: {
                x8 = (u16)descriptor->f4;
                if ((u32)x8 < 3) {
                    if (gResourceLoadSharedPayloadBuffersStorage[x8] == 0) {
                        OS_SPrintf(localizedPayloadPath, *(u32 *)(gHelpWindowObjectId + 4 + x8 * 4), Language_GetResourceIndex());
                        currentEntry->fc = FileEntry_Open(localizedPayloadPath);
                        x9 = FileEntry_GetSize(currentEntry->fc);
                        n = descriptor->allocationHeapId;
                        if (n == 0xff) n = 6;
                        gResourceLoadSharedPayloadBuffersStorage[x8] = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                        FileEntry_StartRead(currentEntry->fc, gResourceLoadSharedPayloadBuffersStorage[x8], x9);
                        gResourceLoadBufferLoadingMask[0] |= 1 << x8;
                        currentEntry->state = 2;
                    } else {
                        if (gResourceLoadBufferLoadingMask[0] & (1 << x8)) currentEntry->state = 1;
                        else currentEntry->state = 0;
                    }
                } else {
                    u32 packedIndexData;
                    u8 *packedArchivePath;
                    x9 = (u16)(descriptor->f4 >> 16);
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
                    currentEntry->fc = FileEntry_OpenPacked(packedIndexData, packedArchivePath, x9, 1);
                    x9 = FileEntry_GetSize(currentEntry->fc);
                    n = descriptor->allocationHeapId;
                    if (n == 0xff) n = 6;
                    currentEntry->f8 = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                    FileEntry_StartRead(currentEntry->fc, currentEntry->f8, x9);
                    currentEntry->state = 2;
                }
                group->entryCount++;
                break;
            }
            case 7: {
                u32 localizedPathFormat = currentEntry->f4;
                OS_SPrintf(localizedResourcePath, localizedPathFormat, Language_GetResourceCode());
                currentEntry->fc = FileEntry_Open(localizedResourcePath);
                x8 = FileEntry_GetSize(currentEntry->fc);
                n = descriptor->allocationHeapId;
                if (n == 0xff) n = 5;
                currentEntry->f8 = Mem_AllocFromHeap(n, x8 >= 0 ? x8 : -x8, 5, 1);
                FileEntry_StartRead(currentEntry->fc, currentEntry->f8, x8);
                currentEntry->state = 2;
                group->entryCount++;
                break;
            }
            case 8:
                currentEntry->f8 = EventAudio_LoadMidi(currentEntry->f4);
                currentEntry->state = 2;
                group->entryCount++;
                break;
            case 9: {
                if (Sound_HasCommonBank(currentEntry->f4) != 0) {
                    currentEntry->state = 1;
                } else {
                    x9 = 0;
                    goto c9a;
                b9a:
                    if (currentEntry->f4 == gResourceLoadCommonBankReplacementIds[x9]) goto d9a;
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
                                currentEntry->fc = n;
                                Sound_UnloadCommonBanks(n);
                                goto d9b;
                            }
                        }
                        x9++;
                    c9b:
                        if ((u32)x9 < 3) goto b9b;
                    }
                d9b:
                    Sound_RequestCommonBanks(currentEntry->f4);
                    currentEntry->state = 2;
                }
                currentEntry->f8 = 0;
                group->entryCount++;
                break;
            }
            case 10: {
                u32 packedIconLoadArgument = currentEntry->f4;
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
                if (iconStripRequestSeen != 0 || currentEntry->f4 == 0) {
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
                ActorCloneLoadParameters *cloneLoadParameters = (ActorCloneLoadParameters *)currentEntry->f4;
                x8 = cloneLoadParameters->sourceUnit;
                currentEntry->f8 = Battle_CloneUnitWithActor(x8, cloneLoadParameters->initialAnimationId, cloneLoadParameters->initialFacing, cloneLoadParameters->initialAnimationFlags);
                if (cloneLoadParameters->positionOverrideMode == 1) {
                    u16 *cloneRenderInstance = UnitActor_GetRenderInstanceByUnit(currentEntry->f8);
                    cloneRenderInstance[0x10] = 0;
                    cloneRenderInstance[0x11] = 0;
                    cloneRenderInstance[0x12] = 0;
                    UnitActor_SetPositionCallbackByUnit(currentEntry->f8, ResourceLoad_SkipActorPositionUpdateCallback);
                }
                currentEntry->f4 = x8;
                currentEntry->state = 2;
                group->entryCount++;
                break;
            }
            case 13:
                if (ResourceLoad_GetEntryDataHeader() != 0) {
                    currentEntry->state = 1;
                } else {
                    if (descriptor->allocationHeapId == 0xff) ResourceLoad_BeginEntryDataPairLoads((u16)descriptor->f4, 7);
                    else ResourceLoad_BeginEntryDataPairLoads((u16)descriptor->f4, descriptor->allocationHeapId);
                    currentEntry->state = 2;
                }
                currentEntry->f8 = 0;
                group->entryCount++;
                break;
            case 15: {
                x8 = UiResource_CopyTextureNamePointers(descriptor->f4, textureNames, 20);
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
                    currentEntry->f8 = existingTexture;
                    if (existingTexture != 0) {
                        if (UiTexture_IsLoadRequestInactive(existingTexture) != 0) currentEntry->state = 0;
                        else currentEntry->state = 1;
                    } else {
                        currentEntry->f8 = UiResourceBatch_RequestTexture(batch, textureNames[x9], 3);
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
                currentEntry->f8 = 0;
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
                        completionEntry->fc = ResourceLoad_StartReferencedTextures(completionEntry->f8, group);
                        if (completionEntry->fc == 0) completionEntry->state = 3;
                    } else if (completionEntry->fc != 0) {
                        if (completionEntry->f8 == completedResourceData) completionEntry->state = 3;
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
