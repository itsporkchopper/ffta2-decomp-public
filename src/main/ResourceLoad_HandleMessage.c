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

typedef struct { u8 type; u8 b1; u8 b2; u8 b3; u32 f4; } ResourceLoadDescriptor;
typedef struct { u8 count; u8 pad[3]; ResourceLoadDescriptor *descriptors; u32 receiver; u32 payload; } ResourceLoadStartInfo;
typedef struct { u8 type; u8 state; u8 b2; u8 g0 : 1; u8 g1 : 1; u8 g2 : 6; u32 f4; u32 f8; u32 fc; } ResourceLoadEntry;
typedef struct { u8 a; u8 b; u8 c; u8 d; u32 f4; } S5;
typedef struct { u32 f0; u16 h4; u8 b6; u8 lo : 4; u8 hi : 4; } S12;
typedef struct {
    u8 pad0[0x7c]; u32 receiver; u32 pad80; u8 completed; u8 entryCount; u8 pad86[2]; u32 payload; u32 f8c; u32 f90; ResourceLoadEntry entries[1];
} ResourceLoadGroupView;

s32 ResourceLoad_HandleMessage(ResourceLoadGroupView *groupObject, u32 *messageWords) {
    ResourceLoadGroupView *group = groupObject;
    u32 *message = messageWords;
    switch (message[0]) {
    case 1: {
        ResourceLoadStartInfo *startInfo = (ResourceLoadStartInfo *)message[1];
        s32 i;
        s32 needsBatch;
        s32 a = 0;
        void *batch;
        u8 xbuf[0x40];
        u8 buf98[0x40];
        ResourceLoadDescriptor *descriptor;
        u8 buf58[0x40];
        u8 buf18[0x40];
        u32 textureNames[20];
        group->completed = a;
        group->receiver = startInfo->receiver;
        needsBatch = a;
        group->payload = startInfo->payload;
        *(u32 *)((u8 *)group + 0x80) = a;
        group->f8c = a;
        i = a;
        group->f90 = a;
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
                needsBatch = 1;
                goto after1;
            }
            break;
        default:
            break;
        }
    next1:
        i++;
        descriptor++;
    cond1:
        if (i < startInfo->count) goto body1;
    after1:
        if (needsBatch != 0) batch = UiResourceBatch_Reserve(group);
        descriptor = startInfo->descriptors;
        i = 0;
        group->entryCount = 0;
        goto cond2;
    body2:
        {
            ResourceLoadEntry *entries;
            ResourceLoadEntry *q;
            s32 x8;
            s32 x9;
            u32 n;
            entries = group->entries;
            n = group->entryCount;
            q = entries + n;
            MI_CpuFill8(q, 0, 0x10);
            entries[n].type = descriptor->type;
            q->b2 = descriptor->b1;
            q->f4 = descriptor->f4;
            switch (descriptor->type) {
            case 0: case 1:
                q->f8 = UiResourceBatch_RequestDsl(batch, descriptor->f4, 2);
                q->state = 2;
                group->entryCount++;
                break;
            case 2:
                q->f8 = UiTexture_FindByName(descriptor->f4);
                if (q->f8 != 0) {
                    if (UiTexture_IsLoadRequestInactive(q->f8) != 0) q->state = 0;
                    else q->state = 1;
                } else {
                    q->f8 = UiResourceBatch_RequestTexture(batch, descriptor->f4, 3);
                    q->state = 2;
                }
                group->entryCount++;
                break;
            case 3: {
                s32 r = MsgGroup_GetLoadState(descriptor->f4);
                switch (r) {
                case 0: {
                    n = descriptor->b1;
                    if (n == 0xff) n = 8;
                    Msg_LoadGroup(n, descriptor->f4, 1);
                    q->state = 2;
                    break;
                }
                case 1:
                    q->state = 1;
                    break;
                case 2:
                    q->state = 0;
                    break;
                }
                q->f8 = 0;
                group->entryCount++;
                break;
            }
            case 4: {
                u8 st;
                if (SystemData_GetTable(descriptor->f4) != 0) {
                    st = 1;
                } else {
                    SystemData_LoadTable(descriptor->f4, -1);
                    st = 2;
                }
                q->state = st;
                q->f8 = 0;
                group->entryCount++;
                break;
            }
            case 5: {
                S5 *s = (S5 *)descriptor->f4;
                u32 c;
                switch (s->a) {
                case 0:
                    c = s->b != 0 ? 1 : 0;
                    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(Unit_ResolveSelector(s->f4 & 0xff)), c);
                    break;
                case 1:
                    c = s->b != 0 ? 1 : 0;
                    EventScript_EnsureChoiceFaceTexture(Unit_GetFaceTextureId(s->f4), c);
                    break;
                }
                q->f8 = 0;
                q->state = 2;
                group->entryCount++;
                break;
            }
            case 6: {
                x8 = (u16)descriptor->f4;
                if ((u32)x8 < 3) {
                    if (gResourceLoadSharedPayloadBuffersStorage[x8] == 0) {
                        OS_SPrintf(buf98, *(u32 *)(gHelpWindowObjectId + 4 + x8 * 4), Language_GetResourceIndex());
                        q->fc = FileEntry_Open(buf98);
                        x9 = FileEntry_GetSize(q->fc);
                        n = descriptor->b1;
                        if (n == 0xff) n = 6;
                        gResourceLoadSharedPayloadBuffersStorage[x8] = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                        FileEntry_StartRead(q->fc, gResourceLoadSharedPayloadBuffersStorage[x8], x9);
                        gResourceLoadBufferLoadingMask[0] |= 1 << x8;
                        q->state = 2;
                    } else {
                        if (gResourceLoadBufferLoadingMask[0] & (1 << x8)) q->state = 1;
                        else q->state = 0;
                    }
                } else {
                    u32 r5;
                    u8 *nm;
                    x9 = (u16)(descriptor->f4 >> 16);
                    r5 = 0;
                    switch (x8) {
                    case 3:
                        r5 = gResourceLoadBufferLoadingMask[3];
                        OS_SPrintf(buf58, gResourceLoadLocalizedTextPathFormats[3], Language_GetResourceIndex());
                        nm = buf58;
                        break;
                    case 4:
                        r5 = gResourceLoadBufferLoadingMask[4];
                        OS_SPrintf(buf58, gResourceLoadLocalizedTextPathFormats[4], Language_GetResourceIndex());
                        nm = buf58;
                        break;
                    case 5:
                        r5 = gResourceLoadBufferLoadingMask[5];
                        OS_SPrintf(buf58, gResourceLoadLocalizedTextPathFormats[5], Language_GetResourceIndex());
                        nm = buf58;
                        break;
                    }
                    q->fc = FileEntry_OpenPacked(r5, nm, x9, 1);
                    x9 = FileEntry_GetSize(q->fc);
                    n = descriptor->b1;
                    if (n == 0xff) n = 6;
                    q->f8 = Mem_AllocFromHeap(n, x9 >= 0 ? x9 : -x9, 5, 1);
                    FileEntry_StartRead(q->fc, q->f8, x9);
                    q->state = 2;
                }
                group->entryCount++;
                break;
            }
            case 7: {
                u32 nm = q->f4;
                OS_SPrintf(buf18, nm, Language_GetResourceCode());
                q->fc = FileEntry_Open(buf18);
                x8 = FileEntry_GetSize(q->fc);
                n = descriptor->b1;
                if (n == 0xff) n = 5;
                q->f8 = Mem_AllocFromHeap(n, x8 >= 0 ? x8 : -x8, 5, 1);
                FileEntry_StartRead(q->fc, q->f8, x8);
                q->state = 2;
                group->entryCount++;
                break;
            }
            case 8:
                q->f8 = EventAudio_LoadMidi(q->f4);
                q->state = 2;
                group->entryCount++;
                break;
            case 9: {
                if (Sound_HasCommonBank(q->f4) != 0) {
                    q->state = 1;
                } else {
                    x9 = 0;
                    goto c9a;
                b9a:
                    if (q->f4 == gResourceLoadCommonBankReplacementIds[x9]) goto d9a;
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
                                q->fc = n;
                                Sound_UnloadCommonBanks(n);
                                goto d9b;
                            }
                        }
                        x9++;
                    c9b:
                        if ((u32)x9 < 3) goto b9b;
                    }
                d9b:
                    Sound_RequestCommonBanks(q->f4);
                    q->state = 2;
                }
                q->f8 = 0;
                group->entryCount++;
                break;
            }
            case 10: {
                u32 v = q->f4;
                u32 s = descriptor->b1;
                u32 lo = (u16)v;
                u32 hi = (u16)(v >> 16);
                if (s == 0xff) s = 5;
                switch (lo) {
                case 0:
                    ItemIcon_StartBankLoad(hi, s);
                    q->state = 2;
                    break;
                case 1:
                    if (ItemIcon_GetPaletteData(hi) != 0) {
                        q->state = 1;
                    } else {
                        ItemIcon_StartPaletteLoad(s);
                        q->state = 2;
                    }
                    break;
                }
                group->entryCount++;
                break;
            }
            case 11:
                if (a != 0 || q->f4 == 0) {
                    q->type = 0x10;
                    q->state = 0;
                } else {
                    q->g0 = 0;
                    if (ItemIcon_GetPaletteData() == 0) {
                        ItemIcon_StartPaletteLoad(5);
                        q->g0 = 1;
                    }
                    a = 1;
                    q->g1 = 1;
                    q->state = 2;
                    group->entryCount++;
                }
                break;
            case 12: {
                S12 *s = (S12 *)q->f4;
                x8 = s->f0;
                q->f8 = Battle_CloneUnitWithActor(x8, s->h4, s->lo, s->b6);
                if (s->hi == 1) {
                    u16 *h = UnitActor_GetRenderInstanceByUnit(q->f8);
                    h[0x10] = 0;
                    h[0x11] = 0;
                    h[0x12] = 0;
                    UnitActor_SetPositionCallbackByUnit(q->f8, ResourceLoad_SkipActorPositionUpdateCallback);
                }
                q->f4 = x8;
                q->state = 2;
                group->entryCount++;
                break;
            }
            case 13:
                if (ResourceLoad_GetEntryDataHeader() != 0) {
                    q->state = 1;
                } else {
                    if (descriptor->b1 == 0xff) ResourceLoad_BeginEntryDataPairLoads((u16)descriptor->f4, 7);
                    else ResourceLoad_BeginEntryDataPairLoads((u16)descriptor->f4, descriptor->b1);
                    q->state = 2;
                }
                q->f8 = 0;
                group->entryCount++;
                break;
            case 15: {
                x8 = UiResource_CopyTextureNamePointers(descriptor->f4, textureNames, 20);
                x9 = 0;
                goto c15;
            b15:
                {
                    ResourceLoadEntry *textureEntries = group->entries;
                    u32 idx = group->entryCount;
                    u32 x;
                    textureEntries[idx].type = 2;
                    q = textureEntries + idx;
                    x = UiTexture_FindByName(textureNames[x9]);
                    q->f8 = x;
                    if (x != 0) {
                        if (UiTexture_IsLoadRequestInactive(x) != 0) q->state = 0;
                        else q->state = 1;
                    } else {
                        q->f8 = UiResourceBatch_RequestTexture(batch, textureNames[x9], 3);
                        q->state = 2;
                    }
                    group->entryCount++;
                    x9++;
                }
            c15:
                if (x9 < x8) goto b15;
                break;
            }
            case 16:
                q->state = 0;
                q->f8 = 0;
                group->entryCount++;
                break;
            default:
                break;
            }
            if (q->type < 14 && q->state == 2) group->f8c |= 1 << q->type;
            descriptor++;
            i++;
        }
    cond2:
        if (i < startInfo->count) goto body2;
        if (needsBatch != 0) UiResourceBatch_EndSubmission(batch);
        UiObj_SetRect(group, 0, 0, 0x100, 0xc0);
        UiObj_ShowTree(group);
        ResourceLoad_Poll(group);
        break;
    }
    case 7: {
        ResourceLoadEntry *q;
        s32 i;
        i = 0;
        goto c7;
    b7:
        {
            q = group->entries + i;
            if (q->state == 2) {
                switch (q->type) {
                case 0: case 2:
                    q->state = 3;
                    break;
                case 1: {
                    u32 v = message[1];
                    if (v == 0) {
                        q->fc = ResourceLoad_StartReferencedTextures(q->f8, group);
                        if (q->fc == 0) q->state = 3;
                    } else if (q->fc != 0) {
                        if (q->f8 == v) q->state = 3;
                    }
                    break;
                }
                }
            }
            i++;
        }
    c7:
        if (i < group->entryCount) goto b7;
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
